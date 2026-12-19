
#include "httpd.h"
#include "page_impl.h"
#include "rtl837x_common.h"
#include "rtl837x_regs.h"
#include "cmd_parser.h"
#include "rtl837x_flash.h"
#include "uip.h"
#include "timer.h"
#include "sessions.h"
#include "html_data.h"
#include "snmp.h"

// #define DEBUG
#include "debug.h"

#define SESSION_TIMEOUT_DEFAULT 3600

/* Seconds of inactivity after which a session cookie stops validating.
 * Configurable with the "session" command, see cmd_parser.c. */
__xdata uint16_t session_timeout = SESSION_TIMEOUT_DEFAULT;

#define CMARK_S 6
#define LOGIN_REDIRECT "HTTP/1.1 302 Found\r\nConnection: close\r\n" \
		       "Content-Length: 0\r\nCache-Control: no-store\r\nLocation: "

#ifdef TELNET_CONSOLE
#include "telnetd.h"
#endif

#pragma codeseg BANK1
#pragma constseg BANK1

extern volatile __xdata uint8_t sfr_data[4];
extern __xdata uint8_t cmd_capture;	/* owned by rtlplayground.c, see write_char_no_syslog() */
extern __code const uint8_t * __code const hex;
extern __code const struct f_data f_data[];
extern __code const char * __code const mime_strings[];
extern __xdata struct flash_region_t flash_region;
extern __xdata uint32_t flash_size;

// Flash buffer to optimize flash writing speed, write_len is the current filling position
extern __xdata uint8_t flash_buf[FLASH_BUF_SIZE];
__xdata uint32_t uptr; // Current flash write position
__xdata uint16_t write_len;

__xdata uint8_t outbuf[TCP_OUTBUF_SIZE];
__xdata uint8_t entry;
__xdata uint16_t slen;
__xdata uint16_t o_idx;
__xdata uint16_t sent_len;
__xdata uint16_t len_left;
__xdata uint16_t cont_len;
__xdata uint32_t cont_addr;

// HTTP header properties
__xdata uint8_t boundary[72];

// a client may split the request anywhere, including inside a boundary or a
// part header, so a configuration upload is parsed only once it is complete;
// sized for a full config sector plus the multipart framing around it
#define CONFIG_UPLOAD_BUF (CONFIG_LEN + 384)
__xdata uint8_t config_upload;
__xdata uint8_t config_buf[CONFIG_UPLOAD_BUF];
// bytes buffered in config_buf so far (HTTP header, POST body, or a firmware
// part header); accumulates across TCP segments
__xdata uint16_t pre_acc;
__xdata uint8_t * __xdata content_type = 0;
__xdata uint8_t * __xdata session = 0;
__xdata uint16_t content_length;

// Global variables holding POST state
__xdata uint16_t bindex; // Current index into the boundary
__xdata uint8_t verify_crc;
__xdata uint32_t max_upload;
__xdata uint16_t short_parsed;

#define POSTBODY_CMD	1
#define POSTBODY_LOGIN	2
#define FIRST_BYTE_TIMEOUT SYS_TICK_HZ
#define REQUEST_TIMEOUT (5 * SYS_TICK_HZ)
/* uIP has exactly one connection slot: reclaim it from a peer that connects and then says nothing */
#define CONN_IDLE_POLLS 100
__xdata uint8_t postbody_endpoint;
static __xdata struct timer request_timer;

enum reset_action { RESET_REBOOT = 1, RESET_FACTORY };

__xdata char passwd[21];
// Up to four logins at once, see sessions.c
__xdata uint8_t authenticated;
__xdata uint32_t now;
__xdata uint8_t conn_idle_polls;

#define TSTATE_NONE		0
#define TSTATE_TX		1
#define TSTATE_ACKED 		2
#define TSTATE_CLOSED 		3
#define TSTATE_POST 		4
#define TSTATE_MULTIPART	5
#define TSTATE_POSTBODY		6
#define TSTATE_HEADER		7

uint8_t httpd_flash_busy(void) __banked
{
	/* HTTP owns slot 0. The optional Telnet console has its own slot. */
	__xdata struct httpd_state *s = &uip_conns[0].appstate;
	return uip_conn_active(0) &&
		(s->tstate == TSTATE_MULTIPART || s->tstate == TSTATE_POST ||
		 (s->tstate == TSTATE_TX && s->reset_pending));
}

extern __xdata uint16_t crc_value;
__xdata uint16_t crc_final;
void crc16_bank1(__xdata uint8_t *v) __naked;


inline uint8_t is_separator(uint8_t c)
{
	return c == ' ' || c == '\t' || c == '?' || c == '=';
}


void httpd_init(void) __banked
{
	config_upload = 0; // xdata is not zeroed by the startup code
	// Start listening to port 80
	uip_listen(HTONS(80));
#ifdef TELNET_CONSOLE
	telnetd_init();
#endif
	// Not through uip_conn: it only points at a connection while uIP is
	// handling one, and nothing has set it yet at init time.
	for (uint8_t i = 0; i < UIP_CONNS; i++)
		uip_conns[i].appstate.tstate = TSTATE_CLOSED;
	session_init();
}


uint8_t find_entry(__xdata uint8_t *e)
{
	uint8_t i, j;

	for (i = 0; f_data[i].len; i++) {
		j = 0;
		while (f_data[i].file[j] && (f_data[i].file[j] == e[j])) {
			j++;
		}
		if ((!f_data[i].file[j]) && (!e[j])) {
			return i;
		}
	}
	return 0xff;
}


bool is_word(__xdata uint8_t *xdata_str_p, __code const uint8_t * __xdata code_str_p)
{
	uint8_t u, c;

	while (1) {
		u = *xdata_str_p++;
		c = *code_str_p++;

		if (c == NUL) {
			if (u != NUL && u != ' ' && u != '\t' && u != ':' && u != '?' && u != '=' && u != '\n' && u != '\r')
				return false;
			return true;
		}

		if (c != u) {
			return false;
		}
	}
}


/* name must be lower-case, starting with the '\n' of the previous line's end */
__xdata uint8_t *header_value(__xdata uint8_t *p, __code const uint8_t *name)
{
	uint8_t u, c;

	while ((c = *name++)) {
		u = *p++;
		if (u >= 'A' && u <= 'Z')
			u += 'a' - 'A';
		if (u != c)
			return 0;
	}
	while (*p == ' ' || *p == '\t')
		p++;
	return p;
}


static bool password_matches(__xdata const uint8_t *value)
{
	if (content_length > 4 + 3 * (sizeof(passwd) - 1))
		return false;
	uint8_t left = content_length - 4;
	for (uint8_t i = 0; passwd[i]; i++) {
		if (!left--)
			return false;
		uint8_t c = *value++;
		if (c == '%') {
			if (left < 2)
				return false;
			left -= 2;
			c = 0;
			for (uint8_t digit = 0; digit < 2; digit++) {
				uint8_t nibble = *value++;
				if (nibble >= '0' && nibble <= '9')
					nibble -= '0';
				else {
					nibble |= 0x20;
					if (nibble < 'a' || nibble > 'f')
						return false;
					nibble -= 'a' - 10;
				}
				c = (c << 4) | nibble;
			}
		} else if (c == '+') {
			c = ' ';
		}
		if (c != (uint8_t)passwd[i])
			return false;
	}
	return left == 0;
}


uint8_t parse_short(__xdata uint8_t *p)
{
	uint8_t err = 1;
	uint8_t c = 0;

	short_parsed = 0;
	while(1) {
		c = *p++ - '0';
		if (c > 9) { break; }
		err = 0;
		if (short_parsed > 6552)
			short_parsed = 0xffff;
		else
			short_parsed = (short_parsed * 10) + c;
	}
	return err;
}


/* Parse one complete decimal parameter. All upper bounds are at most
 * 4094, so the next multiply by ten fits in short_parsed. */
static bool index_query(__xdata uint8_t *p, __code const char * __xdata prefix,
		      __xdata uint8_t min, __xdata uint16_t max)
{
	uint8_t digit;

	if (!p) return false;
	while (*prefix)
		if (*p++ != *prefix++) return false;
	if (!*p || *p == ' ' || *p == '\t') return false;
	short_parsed = 0;
	while (*p && *p != ' ' && *p != '\t') {
		digit = *p++ - '0';
		if (digit > 9) return false;
		short_parsed = short_parsed * 10 + digit;
		if (short_parsed > max) return false;
	}
	return short_parsed >= min;
}

void send_not_found(void)
{
	slen = strtox(outbuf, "HTTP/1.1 404 Not found\r\nConnection: close\r\nContent-Type: text/html\r\n\r\n" \
			      "<!DOCTYPE HTML PUBLIC>\n<title>404 Not Found</title>\n<h1>Not Found</h1>\n");
}


void send_bad_request(void)
{
	slen = strtox(outbuf, "HTTP/1.1 400 Bad Request\r\nConnection: close\r\nContent-Type: text/html\r\n\r\n" \
			      "<!DOCTYPE HTML PUBLIC>\n<title>400 Bad Request</title>\n<h1>Bad Request</h1>\n");
}


void send_to_login(void)
{
	slen = strtox(outbuf, LOGIN_REDIRECT "/login.html\r\n\r\n");
}


void send_unauthorized(void)
{
	slen = strtox(outbuf, "HTTP/1.1 401 Unauthorized\r\nConnection: close\r\n\r\n");
}


void send_length_required(void)
{
	slen = strtox(outbuf, "HTTP/1.1 411 Length Required\r\nConnection: close\r\n\r\n");
}


void send_ok(void)
{
	slen = strtox(outbuf, "HTTP/1.1 200 OK\r\nConnection: close\r\n\r\n");
}


__xdata uint8_t *scan_header(__xdata uint8_t * __xdata p)
{
	__xdata uint8_t *v;

	content_type = 0;
	content_length = 0;
	session = 0;
	authenticated = 0;

	while (!strstart(p, "\r\n\r\n")) {
		dbg_char(*p);
		if (!*p)
			break;
		p++;
		if ((v = header_value(p, "\ncontent-type:")))
			content_type = v;
		else if ((v = header_value(p, "\ncontent-length:"))) {
			parse_short(v);
			content_length = short_parsed;
		} else if ((v = header_value(p, "\ncookie:"))) {
			/* Scan for the "session" key: the header may hold several
			 * cookies in any order. Match "session" not "session=" -
			 * is_word() requires a separator after the match and '=' is
			 * one, so this also rejects a longer key like "sessionx". */
			uint8_t name_start = 1;
			while (*v && *v != '\r' && *v != '\n') {
				if (name_start && is_word(v, "session")) {
					session = v + 8;	/* past "session=" */
					break;
				}
				name_start = *v == ' ' || *v == ';';
				v++;
			}
		}
	}
	if (content_type && is_word(content_type, "multipart/form-data; boundary")) {
		dbg_string("\nFound multipart\n");
		content_type += 30;
		uint8_t i = 0;
		while (i < (sizeof(boundary) - 5) &&
				content_type[i] != '\r' && content_type[i] != '\n') {
			boundary[i + 4] = content_type[i];
			i++;
		}
		// The boundary between parts is "\r\n--" + the boundary given in the header
		boundary[0] = '\r';
		boundary[1] = '\n';
		boundary[2] = '-';
		boundary[3] = '-';
		boundary[i + 4] = 0;
	}

	read_reg_timer(&now);

	if (session)
		session_check();
	return p;
}

/* 0: body incomplete, 1: configuration stored, 2: malformed */
static uint8_t config_take(void)
{
	// #386: needs static, otherwise it still lands in SRAM/DSEG
	static __xdata uint16_t cfg_pos, cfg_hdr, cfg_body, cfg_end, cfg_last, cfg_i;
	__xdata uint8_t cfg_bl, cfg_run;

	cfg_bl = strlen_x(boundary);

	// the body is complete once the closing boundary has arrived
	cfg_last = 0;
	while (1) {
		if (cfg_last + cfg_bl + 1 >= pre_acc)
			return 0;
		if (strstart_x(&config_buf[cfg_last], boundary)
		    && strstart(&config_buf[cfg_last + cfg_bl], "--"))
			break;
		cfg_last++;
	}

	// every part lies ahead of the closing boundary, so it bounds the walk
	cfg_pos = 0;
	while (cfg_pos < cfg_last) {
		if (!strstart_x(&config_buf[cfg_pos], boundary)) {
			cfg_pos++;
			continue;
		}
		cfg_hdr = cfg_pos + cfg_bl;
		cfg_body = cfg_hdr;
		while (1) {
			if (cfg_body + 3 >= cfg_last)
				return 2;
			if (strstart(&config_buf[cfg_body], "\r\n\r\n"))
				break;
			cfg_body++;
		}
		cfg_end = cfg_body;
		cfg_body += 4;
		// reaching cfg_last is a match: the last part ends at the closing boundary
		while (cfg_end < cfg_last && !strstart_x(&config_buf[cfg_end], boundary))
			cfg_end++;
		while (cfg_hdr + 8 < cfg_body) {
			// the part carrying a filename holds the configuration
			if (strstart(&config_buf[cfg_hdr], "filename")) {
				// the payload plus its terminator must fit the sector
				if (cfg_end - cfg_body + 1 > CONFIG_LEN)
					return 2;
				cfg_run = 0;
				for (cfg_i = cfg_body; cfg_i < cfg_end; cfg_i++) {
					if (config_buf[cfg_i] == '\n')
						cfg_run = 0;
					else if (++cfg_run >= CMD_BUF_SIZE - 1)
						return 2;
				}
				config_buf[cfg_end] = 0;
				flash_region.addr = CONFIG_START;
				flash_sector_erase();
				flash_region.addr = CONFIG_START;
				flash_region.len = cfg_end - cfg_body + 1;
				flash_write_bytes(config_buf + cfg_body);
				return 1;
			}
			cfg_hdr++;
		}
		cfg_pos = cfg_end;
	}
	return 2;
}


// unlike scan_header(), keeps no auth state, so it may run on every buffered segment
static uint16_t preamble_payload_start(uint16_t n)
{
	// Skip the HTTP header separator retained by handle_post().
	uint16_t pos = 4;

	while (pos + 3 < n && !strstart(&config_buf[pos], "\r\n\r\n"))
		pos++;
	if (pos + 3 >= n)
		return 0;
	return pos + 4;
}


// Source window for stream_upload(); filled by the caller before the call
__xdata struct {
	__xdata uint8_t *p;
	uint16_t bptr;
	uint16_t plen;
} upload_settings;

/*
 * Reads post data from the http stream and writes it into flash memory
 * Input: upload_settings, set by the caller
 * Returns 1: More data to read, 0: Upload complete, all parts reads
 */
/* ------------------------------------------------------------------------
 * Optional theme store.
 *
 * The firmware image (0x00000 - 0x7FFFF) and the upload staging area
 * (0x80000 - 0xFFFFF) keep their sizes.  A theme is a plain CSS file kept in
 * the flash above both: an 8 byte header page at 0x100000, the CSS bytes from
 * 0x101000 on.  Nothing below 0x100000 is ever touched, so a theme upload can
 * never damage the running firmware or the staging area.
 *
 * Internal RAM is exhausted on this target, so these helpers keep every
 * intermediate in __xdata instead of a local variable.
 * ------------------------------------------------------------------------ */
#define THEME_HDR_ADDR		0x100000ul
#define THEME_DATA_ADDR		0x101000ul
#define THEME_MAX_LEN		0x0c000u	/* 48 KB of CSS */
#define THEME_MIN_FLASH		0x200000ul	/* the header page must exist */

__xdata uint8_t theme_upload;
__xdata uint16_t theme_crc_expected;
__xdata uint8_t theme_hdr[8];
__xdata uint16_t theme_total;
__xdata uint16_t theme_done;
__xdata uint8_t * __xdata post_query;

static void theme_read_hdr(void)
{
	flash_region.addr = THEME_HDR_ADDR;
	flash_region.len = 8;
	flash_read_bulk(theme_hdr);
}

/* Header layout: 'T' 'H' 'M' '1', length lo/hi, crc16 lo/hi.  An erased sector
 * reads back as 0xff, so the magic alone tells "no theme".  A file shorter
 * than 32 bytes counts as "no theme" as well, which is how one is removed. */
static uint8_t theme_present(void)
{
	if (flash_size < THEME_MIN_FLASH)
		return 0;
	theme_read_hdr();
	if (theme_hdr[0] != 'T' || theme_hdr[1] != 'H' || theme_hdr[2] != 'M' || theme_hdr[3] != '1')
		return 0;
	return (theme_hdr[4] | ((uint16_t)theme_hdr[5] << 8)) >= 32 &&
	       (theme_hdr[4] | ((uint16_t)theme_hdr[5] << 8)) <= THEME_MAX_LEN;
}

/* Bodies at or above this size have been seen to wedge the parser while the
 * client is still streaming, leaving the switch unreachable until a power
 * cycle. Refuse them before a single byte reaches the staging area. */
#define THEME_SAFE_LEN	4608u

/* Move the just-received bytes from the staging area to the theme area.  The
 * last partial page is padded; the header length is what is served. */
static void theme_store(void)
{
	theme_total = (uint16_t)(uptr - FIRMWARE_UPLOAD_START);
	theme_done = 0;
	print_string("Storing theme.\n");
	while (theme_done < theme_total) {
		if ((THEME_DATA_ADDR + theme_done) % FLASH_SECTOR_SIZE == 0) {
			flash_region.addr = THEME_DATA_ADDR + theme_done;
			flash_sector_erase();
		}
		flash_region.addr = FIRMWARE_UPLOAD_START + theme_done;
		flash_region.len = FLASH_PAGE_SIZE;
		flash_read_bulk(flash_buf);
		flash_region.addr = THEME_DATA_ADDR + theme_done;
		flash_region.len = FLASH_PAGE_SIZE;
		flash_write_bytes(flash_buf);
		theme_done += FLASH_PAGE_SIZE;
	}

	flash_region.addr = THEME_HDR_ADDR;
	flash_sector_erase();
	flash_buf[0] = 'T';
	flash_buf[1] = 'H';
	flash_buf[2] = 'M';
	flash_buf[3] = '1';
	flash_buf[4] = theme_total & 0xff;
	flash_buf[5] = theme_total >> 8;
	flash_buf[6] = theme_crc_expected & 0xff;
	flash_buf[7] = theme_crc_expected >> 8;
	flash_region.addr = THEME_HDR_ADDR;
	flash_region.len = 8;
	flash_write_bytes(flash_buf);

	slen = strtox(outbuf, "HTTP/1.1 200 OK\r\nContent-Length: 17\r\n"
		"Content-Type: text/plain\r\n\r\n"
		"OK: theme stored\n");
}

uint8_t stream_upload(void)
{
	__xdata struct httpd_state * __xdata s = &(uip_conn->appstate);

	dbg_string("Stream_upload called: ");
	dbg_short(upload_settings.bptr); dbg_char('\n');

	do {
		if (upload_settings.bptr >= upload_settings.plen) {
			s->tstate = TSTATE_POST;
			return 1;
		}
		// Have we reached the end of the part?
		if (!boundary[bindex]) {
			s->tstate = TSTATE_NONE;
			if (uptr + write_len > (uint32_t)FIRMWARE_UPLOAD_START * 2)
				goto past_area;
			dbg_string("len 2: "); dbg_short(write_len); dbg_char(' ');
			if (write_len) {
				flash_region.addr = uptr;
				flash_region.len = write_len;
				flash_write_bytes(flash_buf);
				uptr += write_len;
				write_len = 0;
			}
			if (verify_crc) {
				dbg_string("CRC16: "); dbg_short(crc_final); dbg_char('\n');
				// Both bodies are 33 bytes; Content-Length lets the
				// browser complete the response without waiting for
				// the connection close (which a reset would swallow)
				if (theme_upload) {
					theme_upload = 0;
					if (crc_final == theme_crc_expected) {
						theme_store();
					} else {
						print_string("Theme checksum incorrect! Aborting.\n");
						slen = strtox(outbuf, "HTTP/1.1 400 Bad Request\r\nContent-Length: 28\r\n"
							"Content-Type: text/plain\r\n\r\n"
							"NO: theme checksum mismatch\n");
					}
				} else if (crc_final == 0xb001) {
					print_string("Checksum OK.\nUpload to flash done, will reset!\n");
					slen = strtox(outbuf, "HTTP/1.1 200 OK\r\nContent-Length: 33\r\n"
						"Content-Type: text/plain\r\n\r\n"
						"OK: checksum verified, rebooting\n");
					// Reset once the response is fully ACKed
					s->reset_pending = RESET_REBOOT;
				} else {
					print_string("Checksum incorrect! Aborting.\n");
					slen = strtox(outbuf, "HTTP/1.1 400 Bad Request\r\nContent-Length: 33\r\n"
						"Content-Type: text/plain\r\n\r\n"
						"NO: checksum failed, not applied\n");
				}
			}
			// Make sure there is a 0 at the end of the uploaded data
			if (uptr < (uint32_t)FIRMWARE_UPLOAD_START * 2) {
				flash_buf[0] = 0;
				flash_region.addr = uptr;
				flash_region.len = 1;
				flash_write_bytes(flash_buf);
			}
			if (upload_settings.bptr >= upload_settings.plen)
				return 0;
			return 1;
		}
		if (upload_settings.p[upload_settings.bptr] == boundary[bindex]) {
			if (!bindex)
				crc_final = crc_value;
			crc16_bank1(upload_settings.p + upload_settings.bptr);
			upload_settings.bptr++;
			bindex++;
		} else {
			if (bindex) {
				memcpy(flash_buf + write_len, boundary, bindex);
				write_len += bindex;
				bindex = 0;
			} else {
				crc16_bank1(upload_settings.p + upload_settings.bptr);
				flash_buf[write_len++] = upload_settings.p[upload_settings.bptr++];
			}
			if (write_len >= FLASH_PAGE_SIZE) {
				/* The staged image spans FIRMWARE_UPLOAD_START to twice that,
				 * the span check_and_flash_update_image() reads back. Nothing
				 * else bounds uptr: a body whose closing boundary never arrives
				 * keeps writing, and on a flash exactly this size the address
				 * wraps onto the running image at zero. */
				if (uptr >= (uint32_t)FIRMWARE_UPLOAD_START * 2) {
past_area:
					print_string("Upload runs past the image area! Aborting.\n");
					slen = strtox(outbuf, "HTTP/1.1 400 Bad Request\r\nContent-Length: 30\r\n"
						"Content-Type: text/plain\r\n\r\n"
						"NO: upload exceeds image area\n");
					s->tstate = TSTATE_NONE;
					return 0;
				}
				dbg_string("len: "); dbg_short(write_len); dbg_char(' ');
				dbg_string("CRC16: "); dbg_short(crc_value); dbg_char('\n');
				if (uptr % FLASH_SECTOR_SIZE == 0) {
					flash_region.addr = uptr;
					flash_sector_erase();
				}
				flash_region.addr = uptr;
				flash_region.len = FLASH_PAGE_SIZE;
				flash_write_bytes(flash_buf);
				uptr += FLASH_PAGE_SIZE;
				write_len -= FLASH_PAGE_SIZE;

				// Copy the remaining byte for the next page to the beginning of the buffer.
				if (write_len > 0) {
					memcpy(flash_buf, flash_buf + FLASH_PAGE_SIZE, write_len);
				}
			}
		}
	} while(1);
}


static void handle_config_fragment(__xdata uint8_t *p)
{
	__xdata struct httpd_state * __xdata s = &(uip_conn->appstate);
	__xdata uint16_t frag_len;
	uint8_t taken;

	frag_len = uip_len - (p - (__xdata uint8_t *)uip_appdata);
	if (pre_acc + frag_len >= CONFIG_UPLOAD_BUF) {
		print_string("Configuration too large, aborting.\n");
		config_upload = 0;
		s->tstate = TSTATE_NONE;
		send_bad_request();
		return;
	}
	memcpy(config_buf + pre_acc, p, frag_len);
	pre_acc += frag_len;
	taken = config_take();
	if (!taken) {
		s->tstate = TSTATE_MULTIPART;
		return;
	}
	config_upload = 0;
	s->tstate = TSTATE_NONE;
	if (taken == 2) {
		send_bad_request();
		return;
	}
	send_ok();
}


static void handle_firmware_fragment(__xdata uint8_t *p)
{
	__xdata struct httpd_state * __xdata s = &(uip_conn->appstate);
	__xdata uint16_t frag_len, payload_start;

	frag_len = uip_len - (p - (__xdata uint8_t *)uip_appdata);
	if (pre_acc + frag_len >= CONFIG_UPLOAD_BUF) {
		print_string("Firmware upload header too large, aborting.\n");
		config_upload = 0;
		s->tstate = TSTATE_NONE;
		send_bad_request();
		return;
	}
	memcpy(config_buf + pre_acc, p, frag_len);
	pre_acc += frag_len;
	payload_start = preamble_payload_start(pre_acc);
	if (!payload_start) {
		s->tstate = TSTATE_MULTIPART;
		return;
	}
	dbg_string("Have content octets\n");

	flash_init(0); // Re-initialize flash for non-DIO operation, otherwise flashing fails
	set_sys_led_state(SYS_LED_FAST);

	crc_value = 0;
	bindex = 0;
	write_len = 0;
	// A verdict is only built once the upload part completes;
	// clear any stale response so the completion check in the
	// appcall POST branch cannot send leftovers
	slen = 0;
	upload_settings.p = config_buf;
	upload_settings.bptr = payload_start;
	upload_settings.plen = pre_acc;
	stream_upload();

	dbg_string("Done reading first fragment\n");
}


static void run_cmd_body(__xdata uint8_t *body)
{
	uint16_t hdr_len = strtox(outbuf, HTTP_RESPONSE_TXT);

	slen = hdr_len;
	cmd_capture = 1;
	execute_commands(body);
	if (cmd_capture == 2)
		slen += strtox(outbuf + slen, CMD_TRUNCATED);
	cmd_capture = 0;
	/* Commands that configure something print nothing at all. Saying
	 * so beats an empty body, which reads the same as "nothing ran".
	 * Only on success: a silent failure must not answer with "OK". */
	if (err_status == ERR_OK && slen == hdr_len)
		slen += strtox(outbuf + slen, "OK\n");
	/* On a parse error keep what the parser printed, because that text
	 * is the explanation, and only restate the status. "400 NO" is as
	 * long as "200 OK", so the header does not have to be rebuilt. */
	if (err_status != ERR_OK) {
		outbuf[9] = '4';
		outbuf[10] = '0';
		outbuf[11] = '0';
		outbuf[13] = 'N';
		outbuf[14] = 'O';
	}
}


static void run_login_body(__xdata uint8_t *body)
{
	if (content_length >= 4 && strstart(body, "pwd=") && password_matches(body + 4)) {
		dbg_string("Password accepted!\n");
		read_reg_timer(&now);
		slen = strtox(outbuf, LOGIN_REDIRECT "/index.html\r\n"
				      "Set-Cookie: session=");
		session_new();
		slen += strtox(outbuf + slen, "; Path=/; SameSite=Strict; HttpOnly\r\n\r\n");
	} else {
		dbg_string("Password invalid!\n");
		slen = strtox(outbuf, LOGIN_REDIRECT "/login.html?error=1\r\n\r\n");
	}
}


static uint8_t post_body_take(__xdata uint8_t *p)
{
	uint16_t have;

	if (!content_length) {
		send_length_required();
		return 0;
	}
	if (content_length >= CONFIG_UPLOAD_BUF) {
		send_bad_request();
		return 0;
	}
	have = uip_len - (p - (__xdata uint8_t *)uip_appdata);
	if (have >= content_length) {
		p[content_length] = NUL;
		return 1;
	}
	memcpy(config_buf, p, have);
	pre_acc = have;
	timer_set(&request_timer, REQUEST_TIMEOUT);
	uip_conn->appstate.tstate = TSTATE_POSTBODY;
	return 0;
}


static void post_body_continue(void)
{
	uint16_t take;

	// no header scan runs while the body is pending: content_length is this request's
	take = content_length - pre_acc;
	if (take > uip_len)
		take = uip_len;
	memcpy(config_buf + pre_acc, uip_appdata, take);
	pre_acc += take;
	if (pre_acc < content_length) {
		timer_set(&request_timer, REQUEST_TIMEOUT);
		return;
	}
	config_buf[pre_acc] = NUL;
	uip_conn->appstate.tstate = TSTATE_NONE;
	if (postbody_endpoint == POSTBODY_CMD)
		run_cmd_body(config_buf);
	else
		run_login_body(config_buf);
}



/*
 * Buffer an HTTP request header across TCP receive events. Stop copying at
 * CRLFCRLF so any body bytes in the final segment stay in uip_appdata.
 *
 * Return the body offset in the current receive buffer, 0 while incomplete,
 * or 0xffff after sending an error response.
 */
static uint16_t request_header_take(void)
{
	uint16_t i;

	for (i = 0; i < uip_len; i++) {
		if (pre_acc + 1 >= CONFIG_UPLOAD_BUF) {
			uip_conn->appstate.tstate = TSTATE_NONE;
			send_bad_request();
			return 0xffff;
		}
		config_buf[pre_acc++] = ((__xdata uint8_t *)uip_appdata)[i];
		config_buf[pre_acc] = NUL;
		if (pre_acc >= 4
		    && config_buf[pre_acc - 4] == '\r'
		    && config_buf[pre_acc - 3] == '\n'
		    && config_buf[pre_acc - 2] == '\r'
		    && config_buf[pre_acc - 1] == '\n') {
			uip_conn->appstate.tstate = TSTATE_NONE;
			return i + 1;
		}
	}

	timer_set(&request_timer, REQUEST_TIMEOUT);
	uip_conn->appstate.tstate = TSTATE_HEADER;
	return 0;
}

static void send_theme_json(void)
{
	slen = strtox(outbuf, HTTP_RESPONSE_JSON);
	if (theme_present()) {
		str_code_to_html("{" JSONQUOTE("present") ":1," JSONQUOTE("size") ":");
		itoa16_html(theme_hdr[4] | ((uint16_t)theme_hdr[5] << 8));
		str_code_to_html("," JSONQUOTE("crc") ":");
		itoa16_html(theme_hdr[6] | ((uint16_t)theme_hdr[7] << 8));
		str_code_to_html("}");
	} else {
		str_code_to_html("{" JSONQUOTE("present") ":0}");
	}
}

/* Serve the stored CSS straight out of flash with the same continuation
 * mechanism the embedded files use. */
static void send_theme_css(void)
{
	if (!theme_present()) {
		send_not_found();
		return;
	}
	slen = strtox(outbuf, "HTTP/1.1 200 OK\r\n"
		"Content-Type: text/css; charset=utf-8\r\n"
		"Cache-Control: no-store\r\n"
		"Content-Length: ");
	itoa16_html(theme_hdr[4] | ((uint16_t)theme_hdr[5] << 8));
	str_code_to_html("\r\n\r\n");

	theme_total = theme_hdr[4] | ((uint16_t)theme_hdr[5] << 8);
	len_left = theme_total;
	if (len_left > TCP_OUTBUF_SIZE - slen) {
		cont_len = len_left - (TCP_OUTBUF_SIZE - slen);
		len_left = TCP_OUTBUF_SIZE - slen;
		cont_addr = THEME_DATA_ADDR + len_left;
	}
	flash_region.addr = THEME_DATA_ADDR;
	flash_region.len = len_left;
	flash_read_bulk(outbuf + slen);
	slen += len_left;
}

void handle_post(uint16_t body_off)
{
	__xdata struct httpd_state * __xdata s = &(uip_conn->appstate);
	__xdata uint8_t *p = uip_appdata;
	__xdata uint8_t *request_path = p + 6;

	if (s->tstate == TSTATE_POSTBODY) {
		post_body_continue();
		return;
	}

	// Was the multipart header sent in multiple packets?
	if (s->tstate != TSTATE_MULTIPART) {
		p = config_buf;
		request_path = p + 6;

		dbg_string("Is POST\n");
		p += 5;  // Skip post
		// Find end of request path
		while (*p && !is_separator(*p))
			p++;
		post_query = 0;
		if (*p) {
			if (*p == '?')
				post_query = p + 1;	/* keep ?crc=... for the theme upload */
			*p++ = NUL;
		}

		// Find end of request header
		boundary[0] =NUL;
		p = scan_header(p);
		dbg_string("Boundary: >"); dbg_string_x(boundary); dbg_string("<\n");
		if (!*p) {
			dbg_string("Bad Request!\n");
			send_bad_request();
			return;
		}
		if (!strcmp(request_path, "factory-reset")) {
			if (!authenticated) {
				send_unauthorized();
			} else if (content_length || body_off != uip_len) {
				send_bad_request();
			} else {
				slen = strtox(outbuf, "HTTP/1.1 200 OK\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");
				s->reset_pending = RESET_FACTORY;
			}
			return;
		}
		if (!strcmp(request_path, "logout")) {
			if (content_length || body_off != uip_len)
				send_bad_request();
			else
				session_logout();
			return;
		}
		if (!content_type) {
			send_bad_request();
			return;
		}

		pre_acc = 0;
		p = (__xdata uint8_t *)uip_appdata + body_off;
		if (is_word(request_path, "upload")) {
			if (!authenticated) {
				send_unauthorized();
				return;
			}
			if (flash_size < FIRMWARE_UPLOAD_START*2)
			{
				print_string("Flash too small for firmware upload!\n");
				send_bad_request();
				return;
			}
			print_string("Firmware upload started.");
			config_upload = 0;
			uptr = FIRMWARE_UPLOAD_START;
			verify_crc = 1;
			max_upload = 1024576;
			pre_acc = 0;
		} else if (is_word(request_path, "config")) {
			if (!authenticated) {
				send_unauthorized();
				return;
			}
			dbg_string("Configuration upload\n");
			verify_crc = 0;
			config_upload = 1;
			// config_take() matches CRLF-prefixed delimiters, including the first.
			config_buf[0] = '\r';
			config_buf[1] = '\n';
			pre_acc = 2;
		} else if (is_word(request_path, "theme")) {
			if (!authenticated) {
				send_unauthorized();
				return;
			}
			if (flash_size < THEME_MIN_FLASH) {
				print_string("Flash too small for a theme store!\n");
				send_bad_request();
				return;
			}
			/* The expected CRC-16/ARC travels as ?crc=<decimal>, so the body
			 * stays pure CSS and the browser can compute it from the bytes. */
			theme_crc_expected = 0;
			if (post_query && post_query[0] == 'c' && post_query[1] == 'r' &&
			    post_query[2] == 'c' && post_query[3] == '=' &&
			    !parse_short(post_query + 4))
				theme_crc_expected = short_parsed;
			if (content_length > THEME_SAFE_LEN) {
				print_string("Theme body too large, refusing.\n");
				s->tstate = TSTATE_NONE;
				send_bad_request();
				return;
			}
			print_string("Theme upload started.\n");
			theme_upload = 1;
			config_upload = 0;
			uptr = FIRMWARE_UPLOAD_START;
			verify_crc = 1;
			max_upload = THEME_MAX_LEN;
			pre_acc = 0;
		}
		// Check for other POST requests, which are not multipart, below
	} else {
		dbg_string("Multipart request\n");
	}

	if (s->tstate == TSTATE_MULTIPART || is_word(request_path, "upload") || is_word(request_path, "config") ||
	    is_word(request_path, "theme")) {
		dbg_string("POST upload/config request\n");
		if (!authenticated) {
			send_unauthorized();
			return;
		}
		if (!boundary[0]) {
			dbg_string("Bad request, no boundary!\n");
			send_bad_request();
			return;
		}
		if (config_upload)
			handle_config_fragment(p);
		else
			handle_firmware_fragment(p);
		return;
	} else if (is_word(request_path, "cmd")) {
		if (!authenticated) {
			send_unauthorized();
			return;
		}
		postbody_endpoint = POSTBODY_CMD;
		if (!post_body_take(p))
			return;
		run_cmd_body(p);
		return;
	} else if (is_word(request_path, "login")) {
		dbg_string("POST login\n");

		if (!content_type || !is_word(content_type, "application/x-www-form-urlencoded")) {
			dbg_string("Bad request!\n");
			send_bad_request();
			return;
		}

		postbody_endpoint = POSTBODY_LOGIN;
		if (!post_body_take(p))
			return;
		run_login_body(p);
		return;
	} else {
		send_not_found();
		return;
	}
}


static void tx_send(uint16_t len)
{
	sent_len = len;
	uip_send(outbuf + o_idx, len);
}

static void complete_reset(__xdata struct httpd_state *s)
{
	uint8_t action = s->reset_pending;
	s->reset_pending = 0;
	if (action == RESET_FACTORY)
		flash_default_config();
	reset_chip();
}

void httpd_appcall(void)
{
#ifdef TELNET_CONSOLE
	if (uip_conn->lport == HTONS(TELNET_PORT)) {
		telnetd_appcall();
		return;
	}
#endif
	__xdata struct httpd_state * __xdata s = &(uip_conn->appstate);

	dbg_char('P');
#ifdef DEBUG
	if (uip_newdata())
		write_char('N');
	print_byte(s->tstate);
	write_char(' ');
#endif
	if(uip_connected()) {
		dbg_string("Connected...\n");
		s->tstate = TSTATE_NONE;
		s->reset_pending = 0; // explicitly initialize reused XDATA appstate
		conn_idle_polls = 0;
		if (uip_newdata())
			goto newdata;
		/* A browser may preconnect without sending a request. Release
		 * the only HTTP slot before another navigation times out. */
		timer_set(&request_timer, FIRST_BYTE_TIMEOUT);
	} else if (uip_closed()) {
		dbg_string("Connection closed\n");
		s->tstate = TSTATE_CLOSED;
		if (s->reset_pending && uip_acked() && slen == sent_len)
			complete_reset(s);
	} else if (uip_aborted() || uip_timedout()) {
		dbg_string("Connection aborted\n");
		uip_close();
		s->tstate = TSTATE_CLOSED;
	} else if (uip_poll()) {
		uip_len = 0;
		if (s->tstate == TSTATE_ACKED) {
			dbg_string("Closing because everything has been transmitted\n");
			uip_close();
			s->tstate = TSTATE_CLOSED;
		} else if ((s->tstate == TSTATE_NONE || s->tstate == TSTATE_HEADER ||
			    s->tstate == TSTATE_POSTBODY) && timer_expired(&request_timer)) {
			dbg_string("HTTP request never completed\n");
			uip_abort();
			s->tstate = TSTATE_CLOSED;
		} else if (s->tstate == TSTATE_NONE) {
			if (++conn_idle_polls > CONN_IDLE_POLLS) {
				conn_idle_polls = 0;
				uip_abort();
				s->tstate = TSTATE_CLOSED;
			}
		}
	} else if (uip_acked() && s->tstate == TSTATE_TX) {
		dbg_string("ACK\n");
		if (slen > sent_len) {
			slen -= sent_len;
			o_idx += sent_len;
		} else {
			slen = 0;
		}

		s->tstate = TSTATE_ACKED;

		if (slen > uip_mss()) {
			dbg_string("Sending A: "); dbg_short(slen); dbg_char('\n');
			tx_send(uip_mss());
			s->tstate = TSTATE_TX;
		} else if (slen > 0) {
			dbg_string("Sending B: "); dbg_short(slen); dbg_char('\n');
			tx_send(slen);
			s->tstate = TSTATE_TX;
		} else if (cont_len) {
			dbg_string("CONT cont_len: "); dbg_short(cont_len);
			slen = cont_len > uip_mss() ? uip_mss() : cont_len;
			if (slen > TCP_OUTBUF_SIZE)
				slen = TCP_OUTBUF_SIZE;
			flash_region.addr = cont_addr;
			flash_region.len = slen;
			flash_read_bulk(outbuf);
			o_idx = 0;
			tx_send(slen);
			cont_len -= slen;
			cont_addr += slen;
			s->tstate = TSTATE_TX;
		} else if (s->reset_pending) {
			// The client has acknowledged the complete response.
			complete_reset(s);
		}
	} else if (uip_newdata() && s->tstate == TSTATE_POST) {
		if (config_upload || uip_len <= max_upload) {
			if (!config_upload)
				max_upload -= uip_len;
			upload_settings.p = uip_appdata;
			upload_settings.bptr = 0;
			upload_settings.plen = uip_len;
			stream_upload();
			// A completed part with a built verdict must go out
			// through the normal TX path
			if (s->tstate == TSTATE_NONE && slen)
				goto do_send;
			write_char('.');
		} else {
			send_bad_request();
			goto do_send;
		}
	} else if (uip_newdata() && s->tstate != TSTATE_TX) {
newdata:
		cont_len = 0;
		dbg_char('<'); dbg_short(uip_len); dbg_char('\n');
		__xdata uint8_t *p = uip_appdata;
		uint16_t body_off = 0;
		// Mark end of request header with \0
		p[uip_len] = 0;

		if (s->tstate != TSTATE_MULTIPART && s->tstate != TSTATE_POSTBODY) {
			if (s->tstate != TSTATE_HEADER)
				pre_acc = 0;
			body_off = request_header_take();
			if (!body_off) {
				uip_len = 0;
				return;
			}
			if (body_off == 0xffff)
				goto do_send;
		}

		if (s->tstate == TSTATE_MULTIPART || s->tstate == TSTATE_POSTBODY
		    || is_word(config_buf, "POST")) {
			handle_post(body_off);
			// If this is an ongoing post stream, then wait for the next packet
			if (s->tstate == TSTATE_POST || s->tstate == TSTATE_MULTIPART
			    || s->tstate == TSTATE_POSTBODY) {
				uip_len = 0;
				return;
			}
			goto do_send;
		}

		p = config_buf;
		if (!is_word(p, "GET")) {
			send_bad_request();
			goto do_send;
		}
		dbg_string("GET request ");
		p += 4;
		scan_header(p);
		__xdata uint8_t *q = p;
		while (*p && !is_separator(*p))
			p++;
		__xdata uint8_t * __xdata query_args = *p == '?' ? p + 1 : 0;
		*p = NUL;
		dbg_string_x(q);
		dbg_char('\n');

		s->tstate = TSTATE_NONE;
		entry = find_entry(q);
		dbg_string("Entry is: "); dbg_byte(entry); dbg_char('\n');
		if (entry == 0xff) {
			if (!authenticated) {
				dbg_string("Not authorized!\n");
				send_unauthorized();
				goto do_send;
			}
			dbg_string("Not file entry\n");
			if (!strcmp(q, "/ports.json")) {
				send_ports();
			} else if (!strcmp(q, "/sfp.json")) {
				send_sfp_modules();
			} else if (!strcmp(q, "/traffic.json")) {
				send_traffic(!query_args || !is_word(query_args, "errors=0"));
			} else if (!strcmp(q, "/multicast.json")) {
				send_multicast();
			} else if (!strcmp(q, "/information.json")) {
				send_basic_info();
#ifdef POE_RTL8238B
			} else if (!strcmp(q, "/poe.json")) {
				send_poe();
#endif
			} else if (!strcmp(q, "/vlan.json")) {
				if (!index_query(query_args, "vid=", 1, 4094) || send_vlan(short_parsed))
					send_bad_request();
			} else if (is_word(q, "/counters.json")) {
				uint8_t cport = q[20] - '0';
				if (send_counters(cport))
					send_bad_request();
			} else if (is_word(q, "/dot1x.json")) {
				send_dot1x();
			} else if (is_word(q, "/eee.json")) {
				send_eee();
			} else if (is_word(q, "/bandwidth.json")) {
				send_bandwidth();
			} else if (is_word(q, "/storm.json")) {
				send_storm();
			} else if (!strcmp(q, "/ping.json")) {
				send_ping();
			} else if (!strcmp(q, "/cabletest.json")) {
				send_cabletest();
			} else if (!strcmp(q, "/dhcp_bindings.json")) {
				send_dhcp_bindings();
			} else if (!strcmp(q, "/acl.json")) {
				send_acl();
			} else if (is_word(q, "/aclrule.json")) {
				if (index_query(query_args, "idx=", 1, 64))
					send_acl_rules(short_parsed);
				else send_bad_request();
			} else if (is_word(q, "/aclrange.json")) {
				if (index_query(query_args, "kind=", 0, 2))
					send_acl_ranges(short_parsed);
				else send_bad_request();
			} else if (is_word(q, "/aclmeter.json")) {
				if (index_query(query_args, "idx=", 0, 63))
					send_acl_meters(short_parsed);
				else send_bad_request();
			} else if (!strcmp(q, "/aclfield.json")) {
				send_acl_fields();
			} else if (!strcmp(q, "/aclcounter.json")) {
				send_acl_counters();
			} else if (is_word(q, "/l2.json")) {
				parse_short(q + 13); // e.g.: /l2.json?idx=10
				send_l2(short_parsed);
			} else if (is_word(q, "/l2_del.json")) {
				parse_short(q + 17);
				l2_delete(short_parsed);
			} else if (is_word(q, "/mirror.json")) {
				send_mirror();
			} else if (is_word(q, "/isolation.json")) {
				send_isolation();
			} else if (is_word(q, "/lag.json")) {
				send_lag();
			} else if (is_word(q, "/stp.json")) {
				send_stp();
			} else if (is_word(q, "/lldp.json")) {
				send_lldp();
			} else if (is_word(q, "/stpcnt.json")) {
				send_stp_counters();
			} else if (is_word(q, "/vlanlist.json")) {
				if (!query_args || index_query(query_args, "from=", 1, 4094))
					send_vlanlist(query_args ? short_parsed : 1);
				else send_bad_request();
			} else if (is_word(q, "/snmp_config")) {
				snmp_export_config();
			} else if (is_word(q, "/theme.css")) {
				send_theme_css();
			} else if (is_word(q, "/theme.json")) {
				send_theme_json();
			} else if (is_word(q, "/config")) {
				send_config();
			} else if (is_word(q, "/cmd_log")) {
				send_cmd_log();
			} else if (is_word(q, "/cmd_log_clear")) {
				clear_command_history();
				slen = strtox(outbuf, "HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n");
			} else if (is_word(q, "/reset")) {
				slen = strtox(outbuf, "HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n");
				s->reset_pending = RESET_REBOOT;
			} else {
				send_not_found();
			}
		} else {
			dbg_string("Have entry, authenticated: "); dbg_byte(authenticated); dbg_char('\n');
			/* Serve login at both dashboard URLs in the first connection. */
			if (!authenticated && f_data[entry].start == FDATA_START_index_html) {
				entry = 0;
				while (f_data[entry].start != FDATA_START_login_html)
					entry++;
			}
			if (!authenticated && !(f_data[entry].start == FDATA_START_login_html
						|| f_data[entry].start == FDATA_START_favicon_ico)) {
				send_to_login();
				goto do_send;
			}
			slen = strtox(outbuf, "HTTP/1.1 200 OK\r\nContent-Type: ");
			slen += strtox(outbuf + slen, mime_strings[f_data[entry].mime]);
			/* 'unsafe-inline' is needed for the inline onclick handlers
			 * and the inline <script> on login.html. Connection: close is
			 * required because this httpd closes the connection after every
			 * response; without advertising it a browser reuses the socket
			 * from its keep-alive pool and the next request hits the already
			 * closed connection (a POST is then dropped without a retry). */
			slen += strtox(outbuf + slen, "; charset=UTF-8\r\n");
			if (f_data[entry].gzip)
				slen += strtox(outbuf + slen, "Content-Encoding: gzip\r\n");
			len_left = f_data[entry].len;
			str_code_to_html("Content-Length: ");
			itoa16_html(len_left);
			if (f_data[entry].mime == mime_HTML)
				str_code_to_html("\r\nCache-Control: no-store");
			else
				str_code_to_html("\r\nCache-Control: max-age=60, must-revalidate");
			str_code_to_html("\r\nConnection: close\r\nAccess-Control-Allow-Origin: *\r\nContent-Security-Policy: default-src 'self'; script-src 'self' 'unsafe-inline'; style-src 'self' 'unsafe-inline'; img-src 'self' data:; connect-src 'self'; form-action 'self'\r\n\r\n");

			if (len_left > (TCP_OUTBUF_SIZE - slen)) {
				cont_len = len_left - (TCP_OUTBUF_SIZE - slen);
				len_left = TCP_OUTBUF_SIZE - slen;
				cont_addr = f_data[entry].start + len_left;
			}
			dbg_string("MIME: "); dbg_string(mime_strings[f_data[entry].mime]); dbg_char('\n');
			flash_region.addr = f_data[entry].start;
			flash_region.len = len_left;
			flash_read_bulk(outbuf + slen);
			slen += len_left;
		}
do_send:
		dbg_string("slen: "); dbg_short(slen); dbg_char('\n');
		o_idx = 0;
		if (slen > uip_mss()) {
			dbg_string("Sending a: "); dbg_short(slen); dbg_char('\n');
			tx_send(uip_mss());
			dbg_string("Sending a done\n");
		} else {
			dbg_string("Sending b: "); dbg_short(slen); dbg_char('\n');
			tx_send(slen);
			dbg_string("Sending b done\n");
		}
		s->tstate = TSTATE_TX;
	} else if (uip_rexmit()) { // Connection established, need to rexmit?
		dbg_string("RETRANSMIT requested\n");
		if (sent_len) {
			dbg_string("Sending C: "); dbg_short(sent_len); dbg_char('\n');
			tx_send(sent_len);
			dbg_string("Sending C done\n");
		}
		s->tstate = TSTATE_TX;
		uip_len = 0;
	} else {
		uip_len = 0;
	}
}
