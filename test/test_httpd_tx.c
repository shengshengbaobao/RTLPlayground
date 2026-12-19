/*
 * Host-side bench for the httpd transmit and firmware upload paths.
 *
 * Compiles the UNMODIFIED httpd/httpd.c and uip/uip.c and drives them through a
 * real handshake, GETs with moving receive windows, and multipart POSTs.
 * Everything below the two modules - flash, console, JSON pages - is mocked
 * here, so the bench observes the wire response and the bytes staged to flash.
 *
 * The file served out of the simulated flash carries a position-dependent
 * pattern, so a duplicated or skipped range shows up as a mismatch at a known
 * offset instead of an anonymous "content differs".
 *
 * Run: make -C test    (exit code 0 = all scenarios pass)
 */
#include "stdio.h"
#include "stdlib.h"
#include "string.h"

/* Some hosts ship these in <sys/_endian.h>, and they assign to their argument;
 * uip.h refuses to be included next to them. The firmware definitions are the
 * ones this bench needs, so the host macros go first. */
#undef HTONS
#undef NTOHS

#include "httpd.h"
#include "uip.h"
#include "uip_arp.h"
#include "rtl837x_common.h"
#include "rtl837x_regs.h"
#include "rtl837x_flash.h"
#include "page_impl.h"
#include "html_data.h"
#include "dhcp.h"
#include "dns.h"
#include "telnetd.h"

/* Private to uip.c, and the client needs them to build segments. */
#define TCP_FIN 0x01
#define TCP_SYN 0x02
#define TCP_PSH 0x08
#define TCP_RST 0x04
#define TCP_ACK 0x10

#define TCPH		((struct uip_tcpip_hdr *)&uip_buf[UIP_LLH_LEN])

#define MSS_FULL	1460
#define SMALL_WINDOW	600

/* httpd.c serves this one file without a session, which keeps the bench clear
 * of the login machinery: what is under test is the transmit path. */
#define FILE_START	FDATA_START_login_html
#define FILE_NAME	"/login.html"
#define FILE_LEN	6000
#define PROTECTED_FILE_NAME	"/index.html"
#define PROTECTED_FILE_START	FDATA_START_index_html
#define PROTECTED_FILE_LEN	64
#define STREAM_MAX	16384

static int failures;
static int verbose;

#define CHECK(cond, name) do { \
	if (cond) printf("PASS  %s\n", name); \
	else { printf("FAIL  %s\n", name); failures++; } \
} while (0)

static uint8_t pattern(uint32_t addr)
{
	return (uint8_t)((addr * 7u) + (addr >> 8));
}

/* ---- firmware environment below httpd.c --------------------------------- */

volatile uint8_t sfr_data[4];
volatile uint32_t ticks;
uint8_t cmd_capture;
uint8_t err_status;
const uint8_t * const hex = (const uint8_t *)"0123456789abcdef";
uint16_t crc_value;
uint32_t flash_size = 0x80000;
uint8_t flash_buf[FLASH_BUF_SIZE];
uint8_t rx_headers[16];
struct flash_region_t flash_region;

static uint8_t written_config[CONFIG_LEN];
static uint16_t written_config_len;
static uint32_t config_erase_addr, config_write_addr;
static int config_erases, config_writes;
static uint8_t flash_written[1024];
static size_t flash_written_len;
static uint32_t flash_written_base = FIRMWARE_UPLOAD_START;
static int flash_write_bad, flash_writes_past_area;

const char * const mime_strings[] = { "text/html", "image/svg+xml", "image/x-icon",
			 "image/png", "text/javascript", "text/css", "text/plain" };

const struct f_data f_data[] = {
	{ FILE_NAME, FILE_START, FILE_LEN, mime_HTML, 0 },
	{ PROTECTED_FILE_NAME, PROTECTED_FILE_START, PROTECTED_FILE_LEN, mime_HTML, 0 },
	{ "/", PROTECTED_FILE_START, PROTECTED_FILE_LEN, mime_HTML, 0 },
	{ "/app.js", PROTECTED_FILE_START + PROTECTED_FILE_LEN, 16, mime_JS, 1 },
	{ 0, 0, 0, mime_HTML, 0 },
};

void flash_read_bulk(uint8_t *dst)
{
	for (uint16_t i = 0; i < flash_region.len; i++)
		dst[i] = pattern(flash_region.addr + i);
}

void flash_init(uint8_t enable_dio) { (void)enable_dio; }
void flash_sector_erase(void)
{
	config_erases++;
	config_erase_addr = flash_region.addr;
}

void flash_write_bytes(uint8_t *ptr)
{
	if (flash_region.addr < FIRMWARE_UPLOAD_START) {
		config_writes++;
		config_write_addr = flash_region.addr;
		written_config_len = flash_region.len;
		if (written_config_len <= sizeof(written_config))
			memcpy(written_config, ptr, written_config_len);
		return;
	}
	if (flash_region.addr + flash_region.len > (uint32_t)FIRMWARE_UPLOAD_START * 2
	    || flash_region.addr >= (uint32_t)FIRMWARE_UPLOAD_START * 2) {
		flash_writes_past_area++;
		return;
	}
	if (flash_region.addr != flash_written_base + flash_written_len ||
	    flash_region.len > sizeof(flash_written) - flash_written_len) {
		flash_write_bad = 1;
		return;
	}
	memcpy(flash_written + flash_written_len, ptr, flash_region.len);
	flash_written_len += flash_region.len;
}
const char *get_flash_size_str(void) { return "512 kB"; }
void crc16_bank1(uint8_t *v) { (void)v; }
static unsigned reset_calls;
static unsigned factory_reset_calls;
void reset_chip(void) { reset_calls++; }
void flash_default_config(void) { factory_reset_calls++; }
void delay(uint16_t t) { (void)t; }
void write_char(char c) { (void)c; }
void write_char_no_syslog(char c) { (void)c; }
void itoa_no_syslog(uint8_t v) { (void)v; }
void print_string(const char *p) { (void)p; }
void print_string_no_syslog(const char *p) { (void)p; }
void print_string_newline_no_syslog(const char *p) { (void)p; }
void set_sys_led_state(uint8_t state) { (void)state; }
void cmd_parser(void) { }
void execute_config(void) { }
static unsigned exec_calls;
void execute_commands(uint8_t *p) { (void)p; exec_calls++; }
void clear_command_history(void) { }
struct uip_eth_addr uip_ethaddr;
static uint16_t dhcp_tx_vlan;
static unsigned udp_calls;
static uint16_t udp_datalen;
uint16_t management_vlan, rx_packet_vlan;
struct dns_state dns_state;
void udp_callbacks(void)
{
	if (dhcpd_conn && uip_udp_conn == dhcpd_conn) {
		dhcpd_callback();
		return;
	}
	udp_calls++;
	udp_datalen = uip_datalen();
}
void tcpip_output(void) { }
void tcpip_output_vlan(uint8_t *buffer, uint16_t len, uint16_t vlan)
{
	(void)buffer; (void)len;
	dhcp_tx_vlan = vlan;
}
volatile uint8_t SFR_DATA_24, SFR_DATA_16, SFR_DATA_8, SFR_DATA_0;
void get_random_32(void) { }
static uint32_t fake_now;
void read_reg_timer(uint32_t *tmr) { *tmr = fake_now; }

/* uip-conf.h asks uIP not to define the packet buffer: on the switch it lives
 * at a fixed XDATA address, so the bench provides the storage itself. */
u8_t uip_buf[UIP_CONF_BUFFER_ALLOC_SIZE];

uint16_t strlen_x(const char *s) { return (uint16_t)strlen(s); }

uint16_t strtox(uint8_t *dst, const char *s)
{
	uint16_t n = 0;

	while (s[n]) { dst[n] = (uint8_t)s[n]; n++; }
	return n;
}

void memcpyc(uint8_t *dst, const uint8_t *src, uint16_t len) { memcpy(dst, src, len); }

bool strstart(const uint8_t *a, const uint8_t *b)
{
	while (*b) { if (*a++ != *b++) return false; }
	return true;
}

bool strstart_x(const uint8_t *a, const uint8_t *b) { return strstart(a, b); }

bool send_counters(uint8_t phys_port) { (void)phys_port; return false; }
void send_ports(void) { }
void send_traffic(bool include_errors) { (void)include_errors; }
void send_multicast(void) { }
bool vlan_cpu_update(uint16_t vlan, bool join) { (void)join; return vlan == 7 || vlan == 8; }
void send_basic_info(void) { }
void send_bandwidth(void) { }
void send_storm(void) { }
void send_isolation(void) { }
void send_eee(void) { }
void send_l2(uint16_t idx) { (void)idx; }
void send_ping(void) __reentrant { }
void send_cabletest(void) __banked { }
void send_sfp_modules(void) { }
void send_dhcp_bindings(void) { }
void l2_delete(uint16_t idx) { (void)idx; }
void send_mirror(void) { }
void send_config(void) __banked { }
#ifndef TEST_REAL_SNMP
void snmp_export_config(void) { }
#endif
void send_cmd_log(void) __banked { }
void send_lag(void) { }
void send_stp(void) { }
void send_stp_counters(void) { }
void send_lldp(void) {}
void send_dot1x(void) {}

static unsigned route_endpoint, route_argument;
extern uint8_t outbuf[];
extern uint16_t slen;
static void route_stub(unsigned endpoint, unsigned argument)
{
	route_endpoint = endpoint;
	route_argument = argument;
	slen = strtox(outbuf, "HTTP/1.1 200 OK\r\nConnection: close\r\n\r\n{}");
}
void send_vlanlist(uint16_t start) { route_stub(7, start); }
bool send_vlan(uint16_t vlan) { route_stub(8, vlan); return false; }
void send_acl(void) { route_stub(1, 0); }
void send_acl_rules(uint8_t idx) { route_stub(2, idx); }
void send_acl_ranges(uint8_t kind) { route_stub(3, kind); }
void send_acl_meters(uint8_t idx) { route_stub(4, idx); }
void send_acl_fields(void) { route_stub(5, 0); }
void send_acl_counters(void) { route_stub(6, 0); }

extern uint8_t authenticated;
extern char session_id[];
extern uint32_t last_session_use[];
extern char passwd[21];
extern uint16_t session_timeout;

/* uip.c defines the listen table but no header declares it; the bench reads it
 * to confirm the port httpd_init() asked for is the one uIP is watching. */
extern u16_t uip_listenports[UIP_LISTENPORTS];

/* ---- the simulated client ----------------------------------------------- */

static uint32_t cli_seq;	/* next sequence number we send */
static uint32_t cli_rcv_nxt;	/* next sequence number we expect */
static uint16_t cli_window;	/* what we advertise */
static uint16_t cli_urgp;	/* urgent pointer, sent when TCP_URG is set */

static uint8_t stream[STREAM_MAX];	/* bytes accepted from the server */
static int stream_len;

static uint8_t last_tx[MSS_FULL + 64];	/* payload of the last server segment */
static int last_tx_len;

static uint16_t hton16(uint16_t v)
{
	return (uint16_t)((v << 8) | (v >> 8));
}

static void wr32(uint8_t *p, uint32_t v)
{
	p[0] = v >> 24; p[1] = v >> 16; p[2] = v >> 8; p[3] = v;
}

static uint32_t rd32(const uint8_t *p)
{
	return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
	       ((uint32_t)p[2] << 8) | p[3];
}

static void trace(const char *tag)
{
	if (!verbose)
		return;
	printf("      [%-8s] uip_len=%-5u flags=0x%02x seq=%-6u ack=%-6u | conn: state=0x%02x len=%-5u mss=%-5u tstate=%u\n",
	       tag, uip_len,
	       uip_len ? TCPH->flags : 0,
	       uip_len ? rd32(TCPH->seqno) : 0,
	       uip_len ? rd32(TCPH->ackno) : 0,
	       uip_conns[0].tcpstateflags, uip_conns[0].len, uip_conns[0].mss,
	       uip_conns[0].appstate.tstate);
}

/* Takes in one outgoing segment, if uIP produced one. */
static int harvest(void)
{
	uint8_t *payload;
	uint32_t seq;
	int plen, hlen;

	if (uip_len == 0)
		return -1;

	seq = rd32(TCPH->seqno);
	/* The SYNACK carries the MSS option, so the header is not always 20 B. */
	hlen = (TCPH->tcpoffset >> 4) * 4;
	payload = &uip_buf[UIP_LLH_LEN + 20 + hlen];
	plen = (int)uip_len - 20 - hlen;
	if (plen < 0)
		plen = 0;

	if (plen > 0) {
		last_tx_len = plen > (int)sizeof(last_tx) ? (int)sizeof(last_tx) : plen;
		memcpy(last_tx, payload, last_tx_len);

		/* A real client keeps what continues the stream and drops the
		 * rest, so bytes sent twice under new sequence numbers land in
		 * the file just as they would in a browser. */
		if (seq == cli_rcv_nxt) {
			if (stream_len + plen <= STREAM_MAX) {
				memcpy(stream + stream_len, payload, plen);
				stream_len += plen;
			}
			cli_rcv_nxt += plen;
		}
		if (verbose)
			printf("      server -> %d B, seq %u\n", plen, seq);
	}
	if (TCPH->flags & TCP_SYN)
		cli_rcv_nxt = seq + 1;

	uip_len = 0;
	return plen;
}

static uint16_t client_subnet = 0x0a00;
static uint16_t client_port = 40000;
static uint16_t server_host = 0x0001;
static uint16_t server_port = 80;

static void client_send(uint8_t flags, const char *payload, int plen)
{
	int hlen = 20;

	/* A SYN carries the MSS option, as every real client does: uIP takes the
	 * connection MSS from it, and without one the server has nothing to send
	 * with. */
	if (flags & TCP_SYN)
		hlen = 24;

	memset(uip_buf, 0, UIP_LLH_LEN + 20 + hlen + (plen > 0 ? plen : 0));
	TCPH->vhl = 0x45;
	TCPH->tos = 0;
	TCPH->len[0] = (uint8_t)((20 + hlen + plen) >> 8);
	TCPH->len[1] = (uint8_t)((20 + hlen + plen) & 0xff);
	TCPH->ttl = 64;
	TCPH->proto = UIP_PROTO_TCP;
	TCPH->ipchksum = 0;
	TCPH->srcipaddr[0] = hton16(client_subnet); TCPH->srcipaddr[1] = hton16((server_host & 0xff00) | 2);
	TCPH->destipaddr[0] = hton16(client_subnet); TCPH->destipaddr[1] = hton16(server_host);
	TCPH->srcport = hton16(client_port);
	TCPH->destport = hton16(server_port);
	wr32(TCPH->seqno, cli_seq);
	wr32(TCPH->ackno, cli_rcv_nxt);
	TCPH->tcpoffset = (uint8_t)((hlen / 4) << 4);
	TCPH->flags = flags;
	TCPH->wnd[0] = (uint8_t)(cli_window >> 8);
	TCPH->wnd[1] = (uint8_t)(cli_window & 0xff);
	TCPH->tcpchksum = 0;
	TCPH->urgp[0] = (uint8_t)(cli_urgp >> 8);
	TCPH->urgp[1] = (uint8_t)(cli_urgp & 0xff);

	if (hlen == 24) {
		uint8_t *opt = &uip_buf[UIP_LLH_LEN + 40];

		opt[0] = 2; opt[1] = 4;			/* kind = MSS, length 4 */
		opt[2] = MSS_FULL >> 8; opt[3] = MSS_FULL & 0xff;
	}
	if (plen > 0)
		memcpy(&uip_buf[UIP_LLH_LEN + 20 + hlen], payload, plen);

	uip_len = UIP_LLH_LEN + 20 + hlen + plen;
	uip_input();
	trace("input");
	cli_seq += plen;
	if (flags & TCP_SYN)
		cli_seq++;
	harvest();
}

static void client_ack(uint16_t window)
{
	cli_window = window;
	client_send(TCP_ACK, NULL, 0);
}

static void run_periodic(int rounds)
{
	for (int i = 0; i < rounds; i++) {
		uip_periodic(0);
		trace("timer");
		harvest();
	}
}

static void session_start(uint16_t window)
{
	uip_init();
	httpd_init();
	authenticated = 1;

	cli_seq = 1000;
	cli_rcv_nxt = 0;
	cli_window = window;
	stream_len = 0;
	last_tx_len = 0;

	client_send(TCP_SYN, NULL, 0);
	client_ack(window);
}

static void request_file(uint16_t window)
{
	static const char get[] = "GET " FILE_NAME " HTTP/1.1\r\nHost: sw\r\n\r\n";

	cli_window = window;
	client_send(TCP_ACK | TCP_PSH, get, (int)strlen(get));
}

/* Drains the response, acknowledging every segment with the given window. */
static void drain(uint16_t window)
{
	for (int i = 0; i < 20 && stream_len < STREAM_MAX; i++) {
		client_ack(window);
		run_periodic(1);
	}
}

static int body_offset(void)
{
	for (int i = 0; i + 4 <= stream_len; i++)
		if (!memcmp(stream + i, "\r\n\r\n", 4))
			return i + 4;
	return -1;
}

/* Offset of the first body byte that is not the one the file holds there, or
 * -1 when the body matches, or -2 when no header ever arrived. */
static int first_body_mismatch(void)
{
	int off = body_offset();

	if (off < 0)
		return -2;
	for (int i = 0; i < FILE_LEN && off + i < stream_len; i++)
		if (stream[off + i] != pattern(FILE_START + i))
			return i;
	return -1;
}

static int stream_contains(const char *needle)
{
	size_t n = strlen(needle);

	for (int i = 0; i + (int)n <= stream_len; i++)
		if (!memcmp(stream + i, needle, n))
			return 1;
	return 0;
}

#ifdef TELNET_CONSOLE
static void scenario_telnet_service(void)
{
	unsigned int commands_before = exec_calls;
	uip_init();
	httpd_init();
	strcpy(passwd, "1234");
	ticks = 0;
	server_port = TELNET_PORT;
	cli_seq = 1000;
	cli_rcv_nxt = 0;
	cli_window = MSS_FULL;
	stream_len = 0;
	client_send(TCP_SYN, NULL, 0);
	CHECK(TCPH->flags & TCP_RST, "Telnet port is closed after startup");

	telnet_set_enabled(1);
	client_send(TCP_SYN, NULL, 0);
	client_ack(MSS_FULL);
	CHECK(stream_contains("Password: "), "Telnet opens and prompts for a password");
	client_send(TCP_ACK | TCP_PSH, "wrong\r\n", 7);
	CHECK(!stream_contains("wrong") && exec_calls == commands_before,
	      "Telnet keeps password attempts private and gates commands");
	client_send(TCP_ACK | TCP_PSH, "1234\r\n", 6);
	CHECK(stream_contains("RTLPlayground console") && !stream_contains("1234"),
	      "Telnet accepts the administrator password without echoing it");
	client_send(TCP_ACK | TCP_PSH, "version\r\n", 9);
	CHECK(exec_calls == commands_before + 1, "authenticated Telnet dispatches a CLI command");

	server_port = 80;
	cli_seq = 2000;
	cli_rcv_nxt = 0;
	stream_len = 0;
	authenticated = 1;
	client_send(TCP_SYN, NULL, 0);
	client_ack(MSS_FULL);
	request_file(MSS_FULL);
	CHECK(uip_conn_active(UIP_CONF_TELNET_SLOT) && body_offset() >= 0,
	      "HTTP serves a request while the Telnet slot is occupied");

	telnet_set_enabled(0);
	uip_periodic(UIP_CONF_TELNET_SLOT);
	CHECK(!uip_conn_active(UIP_CONF_TELNET_SLOT) && (TCPH->flags & TCP_RST),
	      "disabling Telnet drops the live session even with output awaiting ACK");
}
#endif

static void login_session_start(void)
{
	session_start(MSS_FULL);
	strcpy(passwd, "1234");
}

static void report(const char *tag)
{
	if (verbose)
		printf("      %s: header %d B, stream %d B, first mismatch %d\n",
		       tag, body_offset(), stream_len, first_body_mismatch());
}

/* ---- scenarios ---------------------------------------------------------- */

/* Instrument check: with a window that never moves, the MSS at ACK time and the
 * length sent earlier are the same number, so the file must arrive intact. If
 * this one fails, the bench is wrong - not the firmware. */
static void scenario_steady_window(void)
{
	session_start(MSS_FULL);
	if (verbose)
		printf("      listen port=0x%04x, initial mss=%u\n",
		       uip_listenports[0], uip_conns[0].initialmss);
	request_file(MSS_FULL);
	drain(MSS_FULL);
	report("steady");

	CHECK(body_offset() >= 0, "control: response carries an HTTP header");
	CHECK(stream_len >= body_offset() + FILE_LEN,
	      "control: the whole file arrives");
	CHECK(first_body_mismatch() == -1,
	      "control: file content without duplicates or gaps");
}

static void scenario_request_with_handshake_ack(void)
{
	uip_init();
	httpd_init();
	authenticated = 1;

	cli_seq = 1000;
	cli_rcv_nxt = 0;
	cli_window = MSS_FULL;
	stream_len = 0;
	last_tx_len = 0;

	client_send(TCP_SYN, NULL, 0);
	request_file(MSS_FULL);
	drain(MSS_FULL);
	report("request with the handshake ACK");

	CHECK(stream_len >= body_offset() + FILE_LEN && first_body_mismatch() == -1,
	      "handshake: a request in the segment that completes it is answered");
}

/* The client stops draining, so the window in the ACK is smaller than the
 * segment that ACK covers. */
static void scenario_shrinking_window(void)
{
	session_start(MSS_FULL);
	request_file(MSS_FULL);
	drain(SMALL_WINDOW);
	report("shrinking");

	CHECK(body_offset() >= 0,
	      "shrinking window: response carries an HTTP header");
	CHECK(stream_len >= body_offset() + FILE_LEN,
	      "shrinking window: the whole file arrives");
	CHECK(first_body_mismatch() == -1,
	      "shrinking window: file content without duplicates or gaps");
}

/* The client catches up, so the window in the ACK is larger than the segment
 * that ACK covers. */
static void scenario_growing_window(void)
{
	session_start(SMALL_WINDOW);
	request_file(SMALL_WINDOW);
	drain(MSS_FULL);
	report("growing");

	CHECK(stream_len >= body_offset() + FILE_LEN,
	      "growing window: the whole file arrives");
	CHECK(first_body_mismatch() == -1,
	      "growing window: file content without duplicates or gaps");
}

/* A segment is lost, a window update shrinks the window while it is still
 * unacknowledged, and the retransmission timer fires. */
static void scenario_rexmit_after_shrink(void)
{
	uint8_t original[MSS_FULL + 64];
	int original_len, early, same = 1;

	session_start(MSS_FULL);
	request_file(MSS_FULL);

	original_len = last_tx_len;
	memcpy(original, last_tx, original_len);

	/* The segment never arrived: take it back out of the client's stream and
	 * send a pure window update, which acknowledges nothing. */
	if (original_len > 0 && stream_len >= original_len) {
		stream_len -= original_len;
		cli_rcv_nxt -= original_len;
	}
	cli_window = SMALL_WINDOW;
	client_send(TCP_ACK, NULL, 0);

	memset(&uip_buf[UIP_LLH_LEN + 40], 0xaa, MSS_FULL);

	last_tx_len = 0;
	run_periodic(UIP_RTO * UIP_RTO_PERIODS);
	early = last_tx_len;
	run_periodic(2 * UIP_RTO_PERIODS);

	if (last_tx_len != original_len || memcmp(last_tx, original, original_len))
		same = 0;

	if (verbose)
		printf("      first %d B, retransmitted %d B\n",
		       original_len, last_tx_len);

	CHECK(original_len > 0, "retransmission: the first segment went out");
	CHECK(!early, "retransmission: none while UIP_RTO periods have not passed");
	CHECK(same, "retransmission: the repeat carries the same bytes");
}

static void scenario_bad_l4_checksum(void)
{
	uip_stats_t chkerr_before;
	uint32_t seq_before;
	int len_before;

	session_start(MSS_FULL);

	chkerr_before = uip_stat.tcp.chkerr;
	len_before = stream_len;
	seq_before = cli_seq;

	rx_headers[1] = RX_TAG_L4_CSUM_BAD;
	request_file(MSS_FULL);
	rx_headers[1] = 0;
	cli_seq = seq_before;

	CHECK(uip_stat.tcp.chkerr == chkerr_before + 1,
	      "bad checksum: the segment is counted as a checksum error");
	CHECK(stream_len == len_before,
	      "bad checksum: the request draws no reply");

	request_file(MSS_FULL);
	drain(MSS_FULL);
	report("bad checksum");

	CHECK(body_offset() >= 0,
	      "bad checksum control: the same request with a good flag is served");
	CHECK(first_body_mismatch() == -1,
	      "bad checksum control: the file that follows is intact");
}

/* Lay a bare IPv4/TCP header into uip_buf with a chosen data offset and option
 * bytes, so a malformed header can be fed to uip_input() directly. */
static void put_tcp(uint8_t flags, uint8_t offset_words, const uint8_t *opt, int optlen,
		    uint32_t seq, uint16_t total_len)
{
	memset(uip_buf, 0, UIP_LLH_LEN + 20 + 20 + (optlen > 0 ? optlen : 0));
	TCPH->vhl = 0x45;
	TCPH->len[0] = (uint8_t)(total_len >> 8);
	TCPH->len[1] = (uint8_t)(total_len & 0xff);
	TCPH->ttl = 64;
	TCPH->proto = UIP_PROTO_TCP;
	TCPH->srcipaddr[0] = hton16(0x0a00); TCPH->srcipaddr[1] = hton16(0x0002);
	TCPH->destipaddr[0] = hton16(0x0a00); TCPH->destipaddr[1] = hton16(0x0001);
	TCPH->srcport = hton16(40000);
	TCPH->destport = hton16(80);
	wr32(TCPH->seqno, seq);
	wr32(TCPH->ackno, cli_rcv_nxt);
	TCPH->tcpoffset = (uint8_t)(offset_words << 4);
	TCPH->flags = flags;
	TCPH->wnd[0] = (uint8_t)(cli_window >> 8);
	TCPH->wnd[1] = (uint8_t)(cli_window & 0xff);
	if (optlen > 0)
		memcpy(&uip_buf[UIP_LLH_LEN + 40], opt, optlen);
}

/* A SYN whose option walk, left unbounded, never terminates: NOOP, then an
 * unknown option of length 255 that wraps an 8-bit cursor from 1 back to 0.
 * With the walk bounded, the SYN is parsed and a SYN-ACK goes out. If this
 * ever regresses the walk spins and the bench hangs - that is the symptom. */
static void scenario_malformed_tcp_options(void)
{
	static const uint8_t opts[4] = { 0x01, 0x03, 0xff, 0x00 };

	uip_init();
	httpd_init();
	cli_window = MSS_FULL;
	cli_rcv_nxt = 0;
	/* uip_init leaves the slot's MSS alone; clear it so the default is seen. */
	uip_conns[0].initialmss = uip_conns[0].mss = 0;
	put_tcp(TCP_SYN, 6 /* 24-byte header */, opts, sizeof(opts), 1000, 44);
	uip_len = UIP_LLH_LEN + 44;
	uip_input();
	CHECK(uip_len && (TCPH->flags & (TCP_SYN | TCP_ACK)) == (TCP_SYN | TCP_ACK),
	      "malformed SYN options: the walk terminates and a SYN-ACK is sent");
	CHECK(uip_conns[0].mss == UIP_TCP_MSS && uip_conns[0].initialmss == UIP_TCP_MSS,
	      "malformed SYN options: no MSS is parsed, the connection keeps the default");
}

/* A segment claiming a 60-byte TCP header (data offset 15) while only 40 bytes
 * arrived. Unguarded, uip_len underflows and uip_appdata is carried past
 * uip_buf (ASan catches the read). Guarded, the segment is dropped and the
 * connection keeps working. */
static void scenario_oversized_data_offset(void)
{
	session_start(MSS_FULL);
	put_tcp(TCP_ACK, 15 /* 60-byte header */, NULL, 0, cli_seq, 40);
	uip_len = UIP_LLH_LEN + 40;
	uip_input();
	CHECK(uip_conn_active(0),
	      "oversized data offset: the segment is dropped, the connection survives");

	stream_len = 0;
	request_file(MSS_FULL);
	drain(MSS_FULL);
	CHECK(first_body_mismatch() == -1,
	      "oversized data offset: a normal request after it still serves the file");
}

/* A SYN advertising MSS 0 (option 02 04 00 00). uip_send clamps to conn->mss,
 * so storing 0 would leave a connection that can never send and holds its slot
 * until timeout. The option must be ignored and the default MSS kept. */
static void scenario_mss_zero(void)
{
	static const uint8_t mss0[4] = { 0x02, 0x04, 0x00, 0x00 };

	uip_init();
	httpd_init();
	cli_window = MSS_FULL;
	cli_rcv_nxt = 0;
	/* uip_init leaves the slot's MSS alone; clear it so the default is seen. */
	uip_conns[0].initialmss = uip_conns[0].mss = 0;
	put_tcp(TCP_SYN, 6 /* 24-byte header */, mss0, sizeof(mss0), 1000, 44);
	uip_len = UIP_LLH_LEN + 44;
	uip_input();
	CHECK(uip_conns[0].mss == UIP_TCP_MSS && uip_conns[0].initialmss == UIP_TCP_MSS,
	      "an advertised MSS of 0 is ignored, the connection keeps the default");
}

#define TCP_URG 0x20

/* A segment with URG set and an urgent pointer past the payload. Advancing
 * uip_appdata by the urgent pointer ran httpd off the end of uip_buf
 * (CVE-2020-17437, ASan SEGVs without the fix); delivered inline, the byte is
 * just data and the connection carries on. */
static void scenario_urg_inline(void)
{
	session_start(MSS_FULL);

	memset(uip_buf, 0, UIP_LLH_LEN + 41);
	TCPH->vhl = 0x45;
	TCPH->len[0] = 0; TCPH->len[1] = 41;	/* 20 IP + 20 TCP + 1 data */
	TCPH->ttl = 64;
	TCPH->proto = UIP_PROTO_TCP;
	TCPH->srcipaddr[0] = hton16(0x0a00); TCPH->srcipaddr[1] = hton16(0x0002);
	TCPH->destipaddr[0] = hton16(0x0a00); TCPH->destipaddr[1] = hton16(0x0001);
	TCPH->srcport = hton16(40000);
	TCPH->destport = hton16(80);
	wr32(TCPH->seqno, cli_seq);
	wr32(TCPH->ackno, cli_rcv_nxt);
	TCPH->tcpoffset = 5 << 4;
	TCPH->flags = TCP_ACK | TCP_URG;
	TCPH->wnd[0] = MSS_FULL >> 8; TCPH->wnd[1] = MSS_FULL & 0xff;
	TCPH->urgp[0] = 0; TCPH->urgp[1] = 2;	/* urgent pointer one past the byte */
	uip_buf[UIP_LLH_LEN + 40] = 'x';
	uip_len = UIP_LLH_LEN + 41;
	uip_input();
	CHECK(uip_conn_active(0),
	      "URG segment: delivered inline, no out-of-bounds, connection survives");
	CHECK(uip_len == 40 && rd32(TCPH->ackno) == cli_seq + 1,
	      "URG segment: the byte is acknowledged, rcv_nxt moves by exactly one");
}

/* A GET with URG set and the urgent pointer inside the request. Delivered
 * inline, httpd sees the whole request and serves the file; skipping the
 * urgent bytes instead would leave it a request with its start missing. */
static void scenario_urg_get(void)
{
	static const char get[] = "GET " FILE_NAME " HTTP/1.1\r\nHost: sw\r\n\r\n";

	session_start(MSS_FULL);
	cli_urgp = 4;
	client_send(TCP_ACK | TCP_PSH | TCP_URG, get, (int)strlen(get));
	cli_urgp = 0;
	drain(MSS_FULL);
	CHECK(first_body_mismatch() == -1,
	      "URG GET: the request is read inline and the file is served");
}

#define ICMPH		((struct uip_icmpip_hdr *)&uip_buf[UIP_LLH_LEN])
#define ECHO_LEN	(20 + 8 + 16)

static void put_echo_request(uint16_t total_len)
{
	memset(uip_buf, 0xa5, sizeof(uip_buf));
	memset(uip_buf, 0, UIP_LLH_LEN + ECHO_LEN);
	ICMPH->vhl = 0x45;
	ICMPH->len[0] = (uint8_t)(total_len >> 8);
	ICMPH->len[1] = (uint8_t)(total_len & 0xff);
	ICMPH->ttl = 64;
	ICMPH->proto = UIP_PROTO_ICMP;
	ICMPH->srcipaddr[0] = hton16(0x0a00); ICMPH->srcipaddr[1] = hton16(0x0002);
	ICMPH->destipaddr[0] = hton16(0x0a00); ICMPH->destipaddr[1] = hton16(0x0001);
	ICMPH->type = 8;
	uip_len = UIP_LLH_LEN + ECHO_LEN;
}

static void scenario_ip_length_beyond_frame(void)
{
	uip_init();

	put_echo_request(ECHO_LEN);
	uip_input();
	CHECK(uip_len == ECHO_LEN && ICMPH->type == 0,
	      "IP length control: an echo request that fits its frame is answered");

	put_echo_request(ECHO_LEN + 1);
	uip_input();
	CHECK(uip_len == 0,
	      "IP length: a packet claiming one byte more than the frame holds is dropped");

	put_echo_request(ECHO_LEN + UIP_LLH_LEN);
	uip_input();
	CHECK(uip_len == 0,
	      "IP length: the link-level header does not count towards the packet");
}


/* Private HTTP lifecycle values; drive the real callback, not a model. */
enum { TSTATE_NONE = 0, TSTATE_TX = 1, TSTATE_POST = 4 };
extern uint16_t slen, cont_len, sent_len, bindex, crc_final, write_len;
extern uint8_t boundary[], verify_crc, outbuf[];
extern struct { uint8_t *p; uint16_t bptr, plen; } upload_settings;
extern uint8_t stream_upload(void);

static void scenario_upload_reset_owner(void)
{
	uint8_t byte = 0;
	uint8_t get[] = "GET " FILE_NAME " HTTP/1.1\r\nHost: sw\r\n\r\n";
	int initialized = 1;

	/* The firmware has one TCP slot. Its appstate can contain stale bytes. */
	uip_conn = &uip_conns[0];
	reset_calls = 0;
	for (unsigned state = 0; state <= 0xff; state++) {
		uip_conn->appstate.tstate = state;
		uip_conn->appstate.reset_pending = 0xaa;
		uip_flags = UIP_CONNECTED;
		httpd_appcall();
		if (uip_conn->appstate.tstate != TSTATE_NONE
		    || uip_conn->appstate.reset_pending != 0)
			initialized = 0;
	}
	CHECK(initialized, "connect initializes both fields for every stale state");
	CHECK(reset_calls == 0, "connection initialization does not reset");

	/* End-of-part verdict with flash/CRC hardware edges mocked. */
	boundary[0] = 0;
	bindex = 0;
	verify_crc = 1;
	crc_final = 0xb001;
	write_len = 0;
	upload_settings.p = &byte;
	upload_settings.bptr = 0;
	upload_settings.plen = 1;
	stream_upload();
	CHECK(uip_conn->appstate.reset_pending == 1,
	      "verified upload records reset intent in its slot");

	uip_conn->appstate.tstate = TSTATE_TX;
	uip_conn->tcpstateflags = UIP_ESTABLISHED;
	CHECK(httpd_flash_busy(), "scheduled reboot waits while the upload verdict is pending");
	uip_conn->mss = MSS_FULL;
	slen = 10;
	sent_len = 5;
	cont_len = 0;
	uip_flags = UIP_ACKDATA;
	httpd_appcall();
	CHECK(reset_calls == 0 && slen == 5 && sent_len == 5,
	      "partial verdict ACK sends the remainder without resetting");
	uip_flags = UIP_ACKDATA;
	httpd_appcall();
	CHECK(reset_calls == 1 && slen == 0,
	      "final verdict ACK resets after all response bytes are acknowledged");
	CHECK(!httpd_flash_busy(), "completed upload releases the scheduled reboot guard");

	/* No verdict ACK: a later connection reuses the same slot. */
	reset_calls = 0;
	uip_conn->appstate.tstate = TSTATE_TX;
	uip_conn->appstate.reset_pending = 1;
	uip_flags = UIP_CONNECTED;
	httpd_appcall();
	CHECK(uip_conn->appstate.tstate == TSTATE_NONE
	      && uip_conn->appstate.reset_pending == 0,
	      "slot reuse clears an unacknowledged upload's reset intent");
	uip_appdata = get;
	uip_len = strlen((char *)get);
	uip_flags = UIP_NEWDATA;
	httpd_appcall();
	CHECK(uip_conn->appstate.tstate == TSTATE_TX && slen > 0,
	      "reused slot serves a subsequent plain GET");
	for (unsigned i = 0; i < 20 && uip_conn->appstate.tstate == TSTATE_TX; i++) {
		uip_flags = UIP_ACKDATA;
		httpd_appcall();
	}
	CHECK(reset_calls == 0 && slen == 0 && cont_len == 0,
	      "subsequent GET response ACKs cannot inherit reset intent");

	for (unsigned i = 0; i < 2; i++) {
		uip_conn->appstate.tstate = TSTATE_TX;
		uip_conn->appstate.reset_pending = 1;
		reset_calls = 0;
		uip_flags = i ? UIP_TIMEDOUT : UIP_ABORT;
		httpd_appcall();
		CHECK(reset_calls == 0, "abort/timeout does not reset");
		uip_flags = UIP_CONNECTED;
		httpd_appcall();
		CHECK(uip_conn->appstate.tstate == TSTATE_NONE
		      && uip_conn->appstate.reset_pending == 0,
		      "connect after abort/timeout clears old upload intent");
		uip_conn->appstate.tstate = TSTATE_TX;
		slen = 0;
		cont_len = 0;
		sent_len = 0;
		uip_flags = UIP_ACKDATA;
		httpd_appcall();
		CHECK(reset_calls == 0, "new connection ACK cannot inherit reset");
	}

	crc_final = 0;
	bindex = 0;
	stream_upload();
	CHECK(uip_conn->appstate.reset_pending == 0,
	      "failed CRC does not request reset");
	CHECK(strstr((char *)outbuf, "HTTP/1.1 400 Bad Request") != NULL,
	      "failed CRC returns an error verdict");
	uip_conn->appstate.tstate = TSTATE_TX;
	sent_len = slen;
	cont_len = 0;
	uip_flags = UIP_ACKDATA;
	httpd_appcall();
	CHECK(reset_calls == 0, "failed CRC verdict ACK does not reset");

}

#define UDPH		((struct uip_udpip_hdr *)&uip_buf[UIP_LLH_LEN])

static void put_udp(uint16_t total_len)
{
	memset(uip_buf, 0, UIP_LLH_LEN + 20 + 8 + 4);
	UDPH->vhl = 0x45;
	UDPH->len[0] = (uint8_t)(total_len >> 8);
	UDPH->len[1] = (uint8_t)(total_len & 0xff);
	UDPH->ttl = 64;
	UDPH->proto = UIP_PROTO_UDP;
	UDPH->srcipaddr[0] = hton16(0x0a00); UDPH->srcipaddr[1] = hton16(0x0002);
	UDPH->destipaddr[0] = hton16(0x0a00); UDPH->destipaddr[1] = hton16(0x0001);
	UDPH->srcport = hton16(40000);
	UDPH->destport = hton16(5353);
	UDPH->udplen = hton16(12);
	uip_len = UIP_LLH_LEN + 20 + 8 + 4;
}

/* An IP length that ends inside the UDP header must not reach the application:
 * the data length is that length minus both headers. */
static void scenario_udp_shorter_than_its_header(void)
{
	uip_ipaddr_t any = { 0, 0 };
	struct uip_udp_conn *c;

	uip_init();
	c = uip_udp_new(&any, 0);
	uip_udp_bind(c, hton16(5353));

	udp_calls = 0;
	put_udp(20 + 8 + 4);
	uip_input();
	CHECK(udp_calls == 1 && udp_datalen == 4,
	      "short UDP control: a whole datagram reaches the application with its length");

	udp_calls = 0;
	put_udp(20 + 4);
	uip_input();
	CHECK(udp_calls == 0,
	      "short UDP: a datagram that ends inside its header is dropped");
	uip_udp_remove(c);
	uip_len = 0;
}

static uint8_t *put_dhcp(uint8_t type, uint8_t client, uint8_t address, uint8_t server)
{
	static const uint8_t cookie[] = {0x63, 0x82, 0x53, 0x63};
	uint8_t *payload = uip_buf + UIP_LLH_LEN + UIP_IPUDPH_LEN;
	uint8_t *opt = payload + 240;

	put_udp(UIP_IPUDPH_LEN + 300);
	memset(payload, 0, 300);
	payload[0] = 1;
	payload[1] = 1;
	payload[2] = 6;
	payload[7] = 42;
	payload[28] = 2;
	payload[33] = client;
	memcpy(payload + 236, cookie, sizeof(cookie));
	*opt++ = 53;
	*opt++ = 1;
	*opt++ = type;
	if (address) {
		const uint8_t request[] = {50, 4, 10, 0, 0, address};
		memcpy(opt, request, sizeof(request));
		opt += sizeof(request);
	}
	if (server) {
		const uint8_t identifier[] = {54, 4, 10, 0, 0, server};
		memcpy(opt, identifier, sizeof(identifier));
		opt += sizeof(identifier);
	}
	*opt = 255;
	UDPH->srcport = hton16(68);
	UDPH->destport = hton16(67);
	UDPH->udplen = hton16(UIP_UDPH_LEN + 300);
	UDPH->destipaddr[0] = UDPH->destipaddr[1] = 0xffff;
	uip_len = UIP_LLH_LEN + UIP_IPUDPH_LEN + 300;
	return payload;
}

static void scenario_dhcp_server(void)
{
	uint8_t *p;

	uip_init();
	uip_hostaddr[0] = hton16(0x0a00); uip_hostaddr[1] = hton16(0x0001);
	uip_draddr[0] = hton16(0x0a00); uip_draddr[1] = hton16(0x00fe);
	uip_netmask[0] = 0xffff; uip_netmask[1] = hton16(0xff00);
	management_vlan = rx_packet_vlan = 7;
	extern struct dhcp_state dhcp_state;
	dhcp_state.state = DHCP_START;
	CHECK(!dhcpd_start() && !dhcpd_conn, "DHCP client mode blocks server startup");
	dhcp_state.state = DHCP_OFF;
	management_vlan = 6;
	CHECK(!dhcpd_start() && !dhcpd_conn, "DHCP cannot start on a nonexistent VLAN");
	management_vlan = 7;
	CHECK(!dhcpd_set_pool(1, 1) && !dhcpd_set_pool(254, 1) &&
	      !dhcpd_set_pool(254, 2) && dhcpd_set_pool(100, 1),
	      "DHCP pool needs a usable address within the subnet");
	CHECK(dhcpd_start() && !dhcpd_set_pool(110, 1), "DHCP server starts with a fixed pool");
	dhcp_start();
	CHECK(dhcp_state.state == DHCP_OFF && dhcpd_conn, "active DHCP server blocks client startup");

	rx_packet_vlan = 8;
	put_dhcp(1, 1, 0, 0);
	uip_input();
	CHECK(!uip_len, "DHCP ignores other VLANs");
	rx_packet_vlan = 7;
	put_dhcp(1, 1, 0, 0);
	UDPH->udplen = hton16(UIP_UDPH_LEN + 299);
	uip_input();
	CHECK(!uip_len, "DHCP rejects an inconsistent UDP length");
	p = put_dhcp(1, 1, 0, 0);
	p[244] = 255;
	p[243] = 54;
	uip_input();
	CHECK(!uip_len, "DHCP rejects an option extending past the payload");
	p = put_dhcp(1, 1, 0, 0);
	uip_input();
	CHECK(uip_len && p[0] == 2 && p[7] == 42 && p[19] == 100 && p[242] == 2,
	      "broadcast DISCOVER receives an OFFER with the original transaction ID");
	put_dhcp(3, 1, 100, 2);
	uip_input();
	CHECK(!uip_len, "DHCP ignores a request selecting another server");
	p = put_dhcp(3, 1, 101, 1);
	uip_input();
	CHECK(uip_len && p[242] == 6, "DHCP NAKs a wrong address requested from this server");
	p = put_dhcp(3, 1, 100, 1);
	uip_input();
	CHECK(uip_len && p[242] == 5 && p[19] == 100, "DHCP ACK confirms the offered address");
	CHECK(!memcmp(p + 255, (uint8_t[]){3, 4, 10, 0, 0, 254}, 6),
	      "DHCP advertises the configured router");
	p = put_dhcp(3, 1, 0, 0);
	memcpy(p + 12, (uint8_t[]){10, 0, 0, 100}, 4);
	uip_input();
	CHECK(uip_len && p[242] == 5 && UDPH->destipaddr[1] == hton16(100) &&
	      dhcpd_conn->ripaddr[1] == 0xffff, "renewal sends one unicast ACK");
	put_dhcp(1, 2, 0, 0);
	uip_input();
	CHECK(!uip_len, "full DHCP pool leaves a second client unanswered");
	p = put_dhcp(7, 1, 0, 1);
	memcpy(p + 12, (uint8_t[]){10, 0, 0, 100}, 4);
	uip_input();
	p = put_dhcp(1, 2, 0, 0);
	uip_input();
	CHECK(uip_len && p[242] == 2, "RELEASE makes the address available again");
	for (uint8_t second = 0; second < 30; second++)
		dhcpd_tick();
	p = put_dhcp(1, 3, 0, 0);
	uip_input();
	CHECK(uip_len && p[242] == 2, "unclaimed OFFER expires");
	dhcpd_stop();
	put_dhcp(1, 4, 0, 0);
	uip_input();
	CHECK(!uip_len, "disabled DHCP server no longer replies");
}

static void scenario_dhcp_settings(void)
{
	static const uint8_t configured[] =
		"0008" "1c20" "c0a80a01" "c0a80afe" "01010101" "08080808" "7802" "01"
		"000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f";
	uint8_t *packet;

	CHECK(dhcpd_configure(configured) && dhcpd_start(), "custom DHCP settings start on VLAN 8");
	rx_packet_vlan = management_vlan;
	packet = put_dhcp(1, 1, 0, 0);
	uip_buf[UIP_LLH_LEN - 2] = 8;
	CHECK(!dhcpd_input() && !dhcp_tx_vlan, "DHCP declines ingress on other VLANs");

	rx_packet_vlan = 8;
	packet = put_dhcp(1, 1, 0, 0);
	uip_buf[UIP_LLH_LEN - 2] = 8;
	CHECK(dhcpd_input() && dhcp_tx_vlan == 8, "DHCP response uses the selected VLAN");
	CHECK(!memcmp(packet + 16, (uint8_t[]){192,168,10,120}, 4) &&
	      !memcmp(packet + 245, (uint8_t[]){192,168,10,1}, 4), "OFFER uses the service IPv4 subnet");
	CHECK(!memcmp(packet + 255, (uint8_t[]){3,4,192,168,10,254,6,8,1,1,1,1,8,8,8,8}, 16),
	      "OFFER carries the configured gateway and both DNS servers");
	CHECK(packet[271] == 43 && packet[272] == 32 && packet[273] == 0 && packet[304] == 31 &&
	      !memcmp(packet + 305, (uint8_t[]){51,4,0,0,28,32,255}, 7),
	      "OFFER carries maximum Option 43 and the configured 7200-second lease");
	CHECK(uip_hostaddr[0] == hton16(0x0a00) && uip_hostaddr[1] == hton16(1),
	      "selecting the service IP preserves the management address");

	memset(uip_buf, 0, 64);
	uip_buf[UIP_LLH_LEN - 2] = 8;
	uip_buf[UIP_LLH_LEN - 1] = 6;
	memcpy(uip_buf + UIP_LLH_LEN, (uint8_t[]){
		0,1,8,0,6,4,0,1,2,0,0,0,0,1,192,168,10,120,
		0,0,0,0,0,0,192,168,10,1
	}, 28);
	uip_len = UIP_LLH_LEN + 28;
	dhcp_tx_vlan = 0;
	CHECK(dhcpd_input() && dhcp_tx_vlan == 8 &&
	      uip_buf[RTL_FRAME_DESC_SIZE + 14 + 7] == 2,
	      "alternate VLAN answers ARP for the DHCP service IP");
	dhcpd_stop();

	CHECK(!dhcpd_configure("0008"), "DHCP rejects truncated configuration");
	CHECK(dhcpd_configure((uint8_t *)"0000003c000000000000000000000000000000006401024142") &&
	      dhcpd_option43_len == 2 && dhcpd_config.option43[1] == 'B',
	      "DHCP accepts printable ASCII Option 43");
}

static void scenario_dhcp_full_subnet(void)
{
	static const uint8_t settings[] =
		"0000" "0e10" "00000000" "0a000080" "00000000" "00000000" "01fe" "00";
	int all_offers = 1;

	CHECK(dhcpd_configure(settings) && dhcpd_start(), "DHCP accepts the full .1 through .254 range");
	rx_packet_vlan = management_vlan;
	for (uint16_t address = 2; address <= 254; address++) {
		if (address == 128)
			continue;
		uint8_t *p = put_dhcp(1, (uint8_t)address, 0, 0);
		uip_input();
		all_offers &= uip_len && p[242] == 2 && p[19] == address;
	}
	CHECK(all_offers, "DHCP offers 252 addresses and skips the server and gateway");
	put_dhcp(1, 1, 0, 0);
	uip_input();
	CHECK(!uip_len, "DHCP does not offer an address after the large pool is full");
	for (uint8_t second = 0; second < 30; second++)
		dhcpd_tick();
	uint8_t *p = put_dhcp(1, 1, 0, 0);
	uip_input();
	CHECK(uip_len && p[19] == 2, "expired offers are available again");
	dhcpd_stop();
}

static void scenario_fragmented_post_header(void)
{
	static const char first[] =
		"POST /login HTTP/1.1\r\n"
		"Host: sw\r\n"
		"Content-Len";
	static const char second[] =
		"gth: 8\r\n"
		"Content-Type: application/x-www-form-urlencoded\r\n"
		"\r\n"
		"pwd=1234";

	login_session_start();
	client_send(TCP_ACK | TCP_PSH, first, (int)strlen(first));
	CHECK(stream_len == 0,
	      "fragmented header: incomplete first fragment has no response");

	client_send(TCP_ACK | TCP_PSH, second, (int)strlen(second));
	CHECK(stream_contains("HTTP/1.1 302 Found\r\n"),
	      "fragmented header: split Content-Length is accepted");
	CHECK(stream_contains("Location: /index.html\r\n"),
	      "fragmented header: login body is parsed after reassembly");
}

static void login_with(const char *body)
{
	static char req[256];

	snprintf(req, sizeof(req),
		 "POST /login HTTP/1.1\r\n"
		 "Content-Length: %d\r\n"
		 "Content-Type: application/x-www-form-urlencoded\r\n"
		 "\r\n%s", (int)strlen(body), body);
	login_session_start();
	strcpy(passwd, "x[^\xc3\xa9");	/* "x[^é" in UTF-8 */
	client_send(TCP_ACK | TCP_PSH, req, (int)strlen(req));
}

static void scenario_login_percent_case(void)
{
	/* RFC 3986 allows either case in a percent escape. A lowercase digit
	 * decoded as uppercase is off by 0x20, which only shows where the
	 * escaped byte lacks that bit: '[' (5b), '^' (5e), and any byte whose
	 * high digit is a letter, like the a9 of 'é'. */
	login_with("pwd=x%5B%5E%C3%A9");
	CHECK(stream_contains("Location: /index.html\r\n"),
	      "login: uppercase percent escapes decode");
	login_with("pwd=x%5b%5e%c3%a9");
	CHECK(stream_contains("Location: /index.html\r\n"),
	      "login: lowercase percent escapes decode");
	login_with("pwd=x%5b%5e%c3%aa");
	CHECK(stream_contains("Location: /login.html?error=1\r\n"),
	      "login: a wrong password is still refused");
	login_with("pwd=x%5b%5e%c3%a");
	CHECK(stream_contains("Location: /login.html?error=1\r\n"),
	      "login: an incomplete percent-encoded character is refused");
}

static void scenario_split_content_type(void)
{
	static const char first[] =
		"POST /login HTTP/1.1\r\n"
		"Content-Length: 8\r\n"
		"Content-Ty";
	static const char second[] =
		"pe: application/x-www-form-urlencoded\r\n"
		"\r\n"
		"pwd=1234";

	login_session_start();
	client_send(TCP_ACK | TCP_PSH, first, (int)strlen(first));
	CHECK(stream_len == 0,
	      "split Content-Type: incomplete header has no response");
	client_send(TCP_ACK | TCP_PSH, second, (int)strlen(second));
	CHECK(stream_contains("Location: /index.html\r\n"),
	      "split Content-Type: field name can span receive events");
}

static void scenario_split_header_terminator(void)
{
	static const char first[] =
		"POST /login HTTP/1.1\r\n"
		"Content-Length: 8\r\n"
		"Content-Type: application/x-www-form-urlencoded\r\n"
		"\r";
	static const char second[] = "\npwd=1234";

	login_session_start();
	client_send(TCP_ACK | TCP_PSH, first, (int)strlen(first));
	CHECK(stream_len == 0,
	      "split terminator: CRLFCR fragment has no premature response");
	client_send(TCP_ACK | TCP_PSH, second, (int)strlen(second));
	CHECK(stream_contains("Location: /index.html\r\n"),
	      "split terminator: CRLFCRLF can span receive events");
}

static void scenario_header_then_body(void)
{
	static const char header[] =
		"POST /login HTTP/1.1\r\n"
		"Content-Length: 8\r\n"
		"Content-Type: application/x-www-form-urlencoded\r\n"
		"\r\n";

	login_session_start();
	client_send(TCP_ACK | TCP_PSH, header, (int)strlen(header));
	CHECK(stream_len == 0,
	      "header-only segment: waits for the declared body");
	client_send(TCP_ACK | TCP_PSH, "pwd=1234", 8);
	CHECK(stream_contains("Location: /index.html\r\n"),
	      "header-only segment: following body completes login");
}

static void scenario_header_with_partial_body(void)
{
	static const char first[] =
		"POST /login HTTP/1.1\r\n"
		"Content-Length: 8\r\n"
		"Content-Type: application/x-www-form-urlencoded\r\n"
		"\r\n"
		"pwd=";

	login_session_start();
	client_send(TCP_ACK | TCP_PSH, first, (int)strlen(first));
	CHECK(stream_len == 0,
	      "partial body: waits when final header segment has only part of body");
	client_send(TCP_ACK | TCP_PSH, "1234", 4);
	CHECK(stream_contains("Location: /index.html\r\n"),
	      "partial body: existing body reassembly takes over correctly");
}

static void scenario_post_header_timeout(void)
{
	static const char partial[] =
		"POST /login HTTP/1.1\r\n"
		"Content-Length: 8\r\n"
		"Content-Type: application/x-www-form-urlencoded\r\n";

	login_session_start();
	ticks = 0;
	client_send(TCP_ACK | TCP_PSH, partial, (int)strlen(partial));
	CHECK(stream_len == 0,
	      "header timeout: incomplete header has no immediate response");

	/* The firmware timeout is 5 seconds; 2000 host ticks is safely beyond it. */
	ticks = 2000;
	run_periodic(1);
	CHECK(!uip_conn_active(0),
	      "header timeout: connection is aborted when the header never completes");
}

static void scenario_oversized_post_header(void)
{
	static const char start[] =
		"POST /login HTTP/1.1\r\n"
		"X-Fill: ";
	char fill[1200];

	login_session_start();
	memset(fill, 'a', sizeof(fill));
	client_send(TCP_ACK | TCP_PSH, start, (int)strlen(start));

	/* Keep extending a header with no CRLFCRLF until the fixed buffer refuses it. */
	for (int i = 0; i < 16 && !stream_contains("400 Bad Request"); i++)
		client_send(TCP_ACK | TCP_PSH, fill, (int)sizeof(fill));

	CHECK(stream_contains("HTTP/1.1 400 Bad Request\r\n"),
	      "oversized header: rejected before the header buffer overflows");
}

static void scenario_fragmented_missing_content_length(void)
{
	static const char first[] =
		"POST /login HTTP/1.1\r\n"
		"Content-Type: application/x-www-form-urlencoded\r\n";
	static const char second[] = "\r\npwd=1234";

	login_session_start();
	client_send(TCP_ACK | TCP_PSH, first, (int)strlen(first));
	client_send(TCP_ACK | TCP_PSH, second, (int)strlen(second));
	CHECK(stream_contains("HTTP/1.1 411 Length Required\r\n"),
	      "fragmented header: missing Content-Length still returns 411");
}


static void scenario_reset_after_ack(void)
{
	static const char get[] =
		"GET /reset HTTP/1.1\r\n"
		"Host: sw\r\n"
		"Cookie: session=0123456789ab\r\n"
		"\r\n";

	session_start(MSS_FULL);
	strcpy(session_id, "0123456789ab");
	reset_calls = 0;

	client_send(TCP_ACK | TCP_PSH, get, (int)strlen(get));
	CHECK(reset_calls == 0 && stream_contains("HTTP/1.1 200 OK\r\nContent-Length: 0\r\n"),
	      "reset: the answer goes out before the switch resets");
	client_ack(MSS_FULL);
	CHECK(reset_calls == 1, "reset: the switch resets once the answer is acknowledged");

	session_start(MSS_FULL);
	strcpy(session_id, "0123456789ab");
	reset_calls = 0;
	client_send(TCP_ACK | TCP_PSH, get, (int)strlen(get));
	CHECK(reset_calls == 0 && stream_contains("HTTP/1.1 200 OK\r\nContent-Length: 0\r\n"),
	      "reset: the answer goes out before a closing client resets");
	client_send(TCP_FIN | TCP_ACK, NULL, 0);
	CHECK(reset_calls == 1, "reset: a FIN carrying the acknowledgement resets as well");
}

static void scenario_fragmented_get_cookie(void)
{
	static const char first[] =
		"GET " PROTECTED_FILE_NAME " HTTP/1.1\r\n"
		"Host: sw\r\n"
		"Cook";
	static const char second[] =
		"ie: session=0123456789ab\r\n"
		"\r\n";

	session_start(MSS_FULL);
	strcpy(session_id, "0123456789ab");

	client_send(TCP_ACK | TCP_PSH, first, (int)strlen(first));
	CHECK(stream_len == 0,
	      "fragmented GET cookie: no redirect before the header completes");

	client_send(TCP_ACK | TCP_PSH, second, (int)strlen(second));
	CHECK(stream_contains("HTTP/1.1 200 OK\r\n"),
	      "fragmented GET cookie: protected index is served");
	CHECK(stream_contains("Content-Length: 64\r\n"),
	      "fragmented GET cookie: session is not lost on the redirected GET");
}

static void scenario_json_routes(void)
{
	static const struct {
		const char *path;
		unsigned endpoint, argument;
	} requests[] = {
		{"/acl.json", 1, 0}, {"/aclrule.json?idx=1", 2, 1},
		{"/aclrule.json?idx=64", 2, 64}, {"/aclrange.json?kind=0", 3, 0},
		{"/aclrange.json?kind=2", 3, 2}, {"/aclmeter.json?idx=0", 4, 0},
		{"/aclmeter.json?idx=63", 4, 63}, {"/aclfield.json", 5, 0},
		{"/aclcounter.json", 6, 0},
		{"/vlanlist.json", 7, 1}, {"/vlanlist.json?from=4094", 7, 4094},
		{"/vlan.json?vid=1", 8, 1}, {"/vlan.json?vid=256", 8, 256},
		{"/vlanlist.json?from=0", 0, 0}, {"/vlanlist.json?from=4095", 0, 0},
		{"/vlan.json?vid=0", 0, 0}, {"/vlan.json?vid=12x", 0, 0},
		{"/aclrule.json", 0, 0}, {"/aclrule.json?idx=", 0, 0},
		{"/aclrule.json?idx=0", 0, 0}, {"/aclrule.json?idx=65", 0, 0},
		{"/aclrule.json?idx=6553601", 0, 0}, {"/aclrule.json?idx=1x", 0, 0},
		{"/aclrange.json?kind=3", 0, 0}, {"/aclmeter.json?idx=64", 0, 0},
	};
	char get[200], label[180];
	for (unsigned i = 0; i < sizeof(requests) / sizeof(requests[0]); i++) {
		session_start(MSS_FULL);
		strcpy(session_id, "0123456789ab");
		route_endpoint = route_argument = 0;
		snprintf(get, sizeof get, "GET %s HTTP/1.1\r\nHost: sw\r\nCookie: session=0123456789ab\r\n\r\n", requests[i].path);
		client_send(TCP_ACK | TCP_PSH, get, (int)strlen(get));
		snprintf(label, sizeof label, "JSON route validates %s", requests[i].path);
		CHECK(route_endpoint == requests[i].endpoint && route_argument == requests[i].argument
		      && stream_contains(requests[i].endpoint ? "HTTP/1.1 200 OK" : "HTTP/1.1 400 Bad Request"), label);
	}
	/* Each new read endpoint must pass the existing session check. */
	for (unsigned i = 0; i < sizeof(requests) / sizeof(requests[0]); i++) {
		if (!requests[i].endpoint) continue;
		session_start(MSS_FULL);
		route_endpoint = 0;
		snprintf(get, sizeof get, "GET %s HTTP/1.1\r\nHost: sw\r\n\r\n", requests[i].path);
		client_send(TCP_ACK | TCP_PSH, get, (int)strlen(get));
		CHECK(!route_endpoint && stream_contains("HTTP/1.1 401"), "JSON endpoint requires authentication");
	}
}

static void scenario_fragmented_get_cookie_value(void)
{
	static const char first[] =
		"GET " PROTECTED_FILE_NAME " HTTP/1.1\r\n"
		"Host: sw\r\n"
		"Cookie: session=012345";
	static const char second[] =
		"6789ab\r\n"
		"\r\n";

	session_start(MSS_FULL);
	strcpy(session_id, "0123456789ab");

	client_send(TCP_ACK | TCP_PSH, first, (int)strlen(first));
	CHECK(stream_len == 0,
	      "fragmented GET cookie value: waits for the rest of the header");
	client_send(TCP_ACK | TCP_PSH, second, (int)strlen(second));
	CHECK(stream_contains("HTTP/1.1 200 OK\r\n"),
	      "fragmented GET cookie value: split session value authenticates");
}

static void scenario_cookie_with_longer_name(void)
{
	static const char get[] =
		"GET " PROTECTED_FILE_NAME " HTTP/1.1\r\n"
		"Host: sw\r\n"
		"Cookie: grafana_session=abcdef; session=0123456789ab\r\n"
		"\r\n";

	session_start(MSS_FULL);
	strcpy(session_id, "0123456789ab");

	client_send(TCP_ACK | TCP_PSH, get, (int)strlen(get));
	CHECK(stream_contains("HTTP/1.1 200 OK\r\n") && stream_contains("Content-Length: 64\r\n"),
	      "cookie: another cookie whose name ends in session does not hide ours");
}

static void scenario_split_get_header_terminator(void)
{
	static const char first[] =
		"GET " PROTECTED_FILE_NAME " HTTP/1.1\r\n"
		"Cookie: session=0123456789ab\r\n"
		"\r";
	static const char second[] = "\n";

	session_start(MSS_FULL);
	strcpy(session_id, "0123456789ab");

	client_send(TCP_ACK | TCP_PSH, first, (int)strlen(first));
	CHECK(stream_len == 0,
	      "fragmented GET terminator: CRLFCR does not trigger parsing");
	client_send(TCP_ACK | TCP_PSH, second, 1);
	CHECK(stream_contains("HTTP/1.1 200 OK\r\n"),
	      "fragmented GET terminator: CRLFCRLF may span receive events");
}

/* The sessions of the login tests below: four in use, slot 1 the least recently used */
#define ID_STRIDE	13	/* SESSION_ID_LENGTH + 1 */

static const char *slot_id(int i)
{
	return session_id + i * ID_STRIDE;
}

static void fill_sessions(void)
{
	static const char *const ids[4] = { "0123456789ab", "aaaaaaaaaaaa", "bbbbbbbbbbbb", "cccccccccccc" };
	static const uint32_t used[4] = { 50, 10, 60, 70 };

	fake_now = 100;
	for (int i = 0; i < 4; i++) {
		strcpy(session_id + i * ID_STRIDE, ids[i]);
		last_session_use[i] = used[i];
	}
}

static int others_kept(int first, int second, int third)
{
	static const char *const ids[4] = { "0123456789ab", "aaaaaaaaaaaa", "bbbbbbbbbbbb", "cccccccccccc" };

	return !strcmp(slot_id(first), ids[first]) && !strcmp(slot_id(second), ids[second]) &&
	       !strcmp(slot_id(third), ids[third]);
}

static void scenario_login_with_valid_cookie_reuses_its_slot(void)
{
	static const char post[] =
		"POST /login HTTP/1.1\r\n"
		"Cookie: session=0123456789ab\r\n"
		"Content-Length: 8\r\n"
		"Content-Type: application/x-www-form-urlencoded\r\n"
		"\r\n"
		"pwd=1234";

	login_session_start();
	fill_sessions();
	client_send(TCP_ACK | TCP_PSH, post, (int)strlen(post));
	CHECK(stream_contains("Location: /index.html\r\n"),
	      "login with a valid cookie: accepted");
	CHECK(strcmp(slot_id(0), "0123456789ab") != 0,
	      "login with a valid cookie: its own slot gets the new id");
	CHECK(others_kept(1, 2, 3),
	      "login with a valid cookie: nobody else is pushed out");
	fake_now = 0;
}

static void scenario_login_without_cookie_replaces_least_recently_used(void)
{
	static const char post[] =
		"POST /login HTTP/1.1\r\n"
		"Content-Length: 8\r\n"
		"Content-Type: application/x-www-form-urlencoded\r\n"
		"\r\n"
		"pwd=1234";

	login_session_start();
	fill_sessions();
	client_send(TCP_ACK | TCP_PSH, post, (int)strlen(post));
	CHECK(stream_contains("Location: /index.html\r\n"),
	      "login without a cookie: accepted");
	CHECK(strcmp(slot_id(1), "aaaaaaaaaaaa") != 0,
	      "login without a cookie: the least recently used slot is taken");
	CHECK(others_kept(0, 2, 3),
	      "login without a cookie: the other three stay");
	fake_now = 0;
}

static void scenario_logout(void)
{
	static const char post[] =
		"POST /logout HTTP/1.1\r\n"
		"Cookie: session=aaaaaaaaaaaa\r\n"
		"Content-Length: 0\r\n\r\n";

	login_session_start();
	fill_sessions();
	client_send(TCP_ACK | TCP_PSH, post, (int)strlen(post));
	CHECK(stream_contains("HTTP/1.1 303 See Other\r\n") &&
	      stream_contains("Location: /login.html\r\n") && stream_contains("Max-Age=0;"),
	      "logout: redirect to login and expire the browser cookie");
	CHECK(!*slot_id(1) && others_kept(0, 2, 3),
	      "logout: invalidate only the session that logged out");
	fake_now = 0;
}

static int cookie_opens(const char *cookie, const char *stored)
{
	char get[256];

	snprintf(get, sizeof(get), "GET " PROTECTED_FILE_NAME " HTTP/1.1\r\nHost: sw\r\n%s\r\n", cookie);
	session_start(MSS_FULL);
	strcpy(session_id, stored);
	last_session_use[0] = fake_now;
	client_send(TCP_ACK | TCP_PSH, get, (int)strlen(get));
	return stream_contains("HTTP/1.1 200 OK\r\n") && stream_contains("Content-Length: 64\r\n");
}

/* Only the stored session id opens a protected page, and only while it is
 * fresh. An empty slot must not match an empty cookie value. */
static void scenario_session_cookie_must_match(void)
{
	static const char post[] =
		"POST /login HTTP/1.1\r\n"
		"Content-Length: 8\r\n"
		"Content-Type: application/x-www-form-urlencoded\r\n"
		"\r\n"
		"pwd=4321";
	static const char get[] =
		"GET " PROTECTED_FILE_NAME " HTTP/1.1\r\n"
		"Host: sw\r\n"
		"Cookie: session=0123456789ab\r\n"
		"\r\n";

	CHECK(cookie_opens("Cookie: session=0123456789ab\r\n", "0123456789ab"),
	      "session control: the stored id opens the protected page");
	CHECK(!cookie_opens("Cookie: session=0123456789ac\r\n", "0123456789ab"),
	      "session: an id that differs in its last character is refused");
	CHECK(!cookie_opens("Cookie: session=0123456789a\r\n", "0123456789ab"),
	      "session: a prefix of the id is refused");
	CHECK(!cookie_opens("Cookie: session=0123456789abc\r\n", "0123456789ab"),
	      "session: the id with a character added is refused");
	CHECK(!cookie_opens("Cookie: session=\r\n", "0123456789ab"),
	      "session: an empty value is refused");
	CHECK(!cookie_opens("Cookie: session=\r\n", ""),
	      "session: an empty value does not match an empty slot");
	CHECK(!cookie_opens("", "0123456789ab"),
	      "session: no cookie at all is refused");

	session_timeout = 200;
	fake_now = 1000;
	session_start(MSS_FULL);
	strcpy(session_id, "0123456789ab");
	last_session_use[0] = 0;
	client_send(TCP_ACK | TCP_PSH, get, (int)strlen(get));
	CHECK(stream_contains("Content-Length: 6000\r\n"),
	      "session: an id that has not been used for longer than the timeout is refused");
	fake_now = 0;

	login_session_start();
	client_send(TCP_ACK | TCP_PSH, post, (int)strlen(post));
	CHECK(stream_contains("Location: /login.html?error=1\r\n") && !stream_contains("Set-Cookie"),
	      "login: a wrong password gets no session");
}

static void scenario_fragmented_get_without_cookie(void)
{
	static const char first[] =
		"GET " PROTECTED_FILE_NAME " HTTP/1.1\r\n"
		"Host: sw\r\n";
	static const char second[] = "\r\n";

	session_start(MSS_FULL);
	strcpy(session_id, "0123456789ab");

	client_send(TCP_ACK | TCP_PSH, first, (int)strlen(first));
	client_send(TCP_ACK | TCP_PSH, second, (int)strlen(second));
	drain(MSS_FULL);
	CHECK(stream_contains("HTTP/1.1 200 OK\r\n") && stream_contains("Content-Length: 6000\r\n"),
	      "fragmented GET without cookie: the dashboard URL serves login");
	CHECK(first_body_mismatch() == -1 && stream_len - body_offset() == FILE_LEN,
	      "fragmented GET without cookie: only the login file body is served");
}

static void scenario_http_preconnect(void)
{
	static const char root[] = "GET / HTTP/1.1\r\nHost: sw\r\n\r\n";
	static const char rest[] = " / HTTP/1.1\r\nHost: sw\r\n\r\n";

	/* Chrome may leave a speculative connection unused after a cached
	 * favicon. The next navigation can come from another socket. */
	ticks = 0xfff0;
	session_start(MSS_FULL);
	ticks += SYS_TICK_HZ - 1;
	run_periodic(1);
	CHECK(uip_conn_active(0), "preconnect: allow time for the initial request");
	ticks++;
	run_periodic(1);
	CHECK(!uip_conn_active(0) && (TCPH->flags & TCP_RST),
	      "preconnect: release a silent socket after one second across tick wrap");

	/* A new handshake must work without reinitializing uIP or httpd. */
	client_port = 40001;
	cli_seq = 4000;
	cli_rcv_nxt = 0;
	client_send(TCP_SYN, NULL, 0);
	client_ack(MSS_FULL);
	client_send(TCP_ACK | TCP_PSH, root, sizeof(root) - 1);
	drain(MSS_FULL);
	CHECK(body_offset() >= 0 && stream_len - body_offset() == FILE_LEN && first_body_mismatch() == -1,
	      "preconnect: the next navigation receives the complete login page");
	client_port = 40000;

	session_start(MSS_FULL);
	ticks += SYS_TICK_HZ - 1;
	client_send(TCP_ACK | TCP_PSH, "GET", 3);
	ticks += 2 * SYS_TICK_HZ;
	run_periodic(1);
	CHECK(uip_conn_active(0), "preconnect: the first bytes switch to the header timeout");
	client_send(TCP_ACK | TCP_PSH, rest, sizeof(rest) - 1);
	drain(MSS_FULL);
	CHECK(body_offset() >= 0 && stream_len - body_offset() == FILE_LEN && first_body_mismatch() == -1,
	      "preconnect: a delayed header still completes");
}

static void scenario_first_login_navigation(void)
{
	static const char root[] = "GET / HTTP/1.1\r\nHost: sw\r\n\r\n";
	static const char asset[] = "GET /app.js HTTP/1.1\r\nHost: sw\r\n\r\n";
	static const char auth_asset[] =
		"GET /app.js HTTP/1.1\r\nHost: sw\r\nCookie: session=0123456789ab\r\n\r\n";

	session_start(MSS_FULL);
	client_send(TCP_ACK | TCP_PSH, root, (int)strlen(root));
	drain(MSS_FULL);
	CHECK(stream_contains("HTTP/1.1 200 OK\r\n") && stream_contains("Cache-Control: no-store\r\n")
	      && !stream_contains("Location:") && first_body_mismatch() == -1 && stream_len - body_offset() == FILE_LEN,
	      "first navigation: the root serves the complete login page without a redirect");

	session_start(MSS_FULL);
	client_send(TCP_ACK | TCP_PSH, asset, (int)strlen(asset));
	CHECK(stream_contains("HTTP/1.1 302 Found\r\n") && stream_contains("Location: /login.html\r\n")
	      && stream_contains("Content-Length: 0\r\n"),
	      "first navigation: JavaScript stays protected behind login");

	session_start(MSS_FULL);
	strcpy(session_id, "0123456789ab");
	client_send(TCP_ACK | TCP_PSH, auth_asset, (int)strlen(auth_asset));
	CHECK(stream_contains("Content-Encoding: gzip\r\n") && stream_contains("Content-Length: 16\r\n")
	      && stream_len - body_offset() == 16,
	      "static gzip response: Content-Length counts bytes on the wire");
}

static void scenario_post_path_without_separator(void)
{
	static const char logged_in[] =
		"POST /cmd HTTP/1.1\r\n"
		"Cookie: session=0123456789ab\r\n"
		"Content-Length: 7\r\n"
		"Content-Type: text/plain\r\n"
		"\r\n"
		"vlan 5\n";
	static const char bare[] = "POST /cmd\r\n\r\nvlan 6\n";

	session_start(MSS_FULL);
	strcpy(session_id, "0123456789ab");
	last_session_use[0] = fake_now;
	exec_calls = 0;
	client_send(TCP_ACK | TCP_PSH, logged_in, (int)strlen(logged_in));
	CHECK(exec_calls == 1,
	      "POST path without separator: control request with a cookie runs");

	session_start(MSS_FULL);
	strcpy(session_id, "0123456789ab");
	last_session_use[0] = fake_now;
	client_send(TCP_ACK | TCP_PSH, bare, (int)strlen(bare));
	CHECK(exec_calls == 1,
	      "POST path without separator: headers of the previous request do not authenticate it");
	CHECK(stream_contains("HTTP/1.1 400 Bad Request\r\n"),
	      "POST path without separator: the request is refused");
}

static void scenario_factory_reset(void)
{
	static const char get[] =
		"GET /factory-reset HTTP/1.1\r\nHost: sw\r\n"
		"Cookie: session=0123456789ab\r\n\r\n";
	static const char unauth[] =
		"POST /factory-reset HTTP/1.1\r\nHost: sw\r\nContent-Length: 0\r\n\r\n";
	static const char request[] =
		"POST /factory-reset HTTP/1.1\r\nHost: sw\r\n"
		"Cookie: session=0123456789ab\r\nContent-Length: 0\r\n\r\n";

	reset_calls = factory_reset_calls = 0;
	session_start(MSS_FULL);
	strcpy(session_id, "0123456789ab");
	last_session_use[0] = fake_now;
	client_send(TCP_ACK | TCP_PSH, get, sizeof(get) - 1);
	drain(MSS_FULL);
	CHECK(stream_contains("HTTP/1.1 404") && !factory_reset_calls && !reset_calls,
	      "factory reset: GET cannot change the configuration");

	session_start(MSS_FULL);
	client_send(TCP_ACK | TCP_PSH, unauth, sizeof(unauth) - 1);
	drain(MSS_FULL);
	CHECK(stream_contains("HTTP/1.1 401") && !factory_reset_calls && !reset_calls,
	      "factory reset: a valid session is required");

	session_start(MSS_FULL);
	strcpy(session_id, "0123456789ab");
	last_session_use[0] = fake_now;
	cli_window = 16;
	client_send(TCP_ACK | TCP_PSH, request, sizeof(request) - 1);
	CHECK(!factory_reset_calls && !reset_calls,
	      "factory reset: wait for the success response ACK before changing flash");
	client_ack(MSS_FULL);
	CHECK(!factory_reset_calls && !reset_calls,
	      "factory reset: a partial ACK does not reset the switch");
	drain(MSS_FULL);
	CHECK(stream_contains("HTTP/1.1 200 OK") && factory_reset_calls == 1 && reset_calls == 1,
	      "factory reset: after the complete response, restore defaults and reboot once");
}

static void scenario_get_header_timeout(void)
{
	static const char partial[] =
		"GET " PROTECTED_FILE_NAME " HTTP/1.1\r\n"
		"Host: sw\r\n"
		"Cookie: session=012345";

	session_start(MSS_FULL);
	strcpy(session_id, "0123456789ab");
	ticks = 0;

	client_send(TCP_ACK | TCP_PSH, partial, (int)strlen(partial));
	CHECK(stream_len == 0,
	      "fragmented GET timeout: incomplete header has no immediate response");

	ticks = 2000;
	run_periodic(1);
	CHECK(!uip_conn_active(0),
	      "fragmented GET timeout: incomplete request is eventually aborted");
}

static void scenario_oversized_get_header(void)
{
	static const char start[] =
		"GET " PROTECTED_FILE_NAME " HTTP/1.1\r\n"
		"X-Fill: ";
	char fill[1200];

	session_start(MSS_FULL);
	memset(fill, 'a', sizeof(fill));

	client_send(TCP_ACK | TCP_PSH, start, (int)strlen(start));
	for (int i = 0; i < 16 && !stream_contains("400 Bad Request"); i++)
		client_send(TCP_ACK | TCP_PSH, fill, (int)sizeof(fill));

	CHECK(stream_contains("HTTP/1.1 400 Bad Request\r\n"),
	      "oversized GET header: fixed header buffer is bounds checked");
}

static void scenario_split_method_names(void)
{
	static const char get[] =
		"GET " PROTECTED_FILE_NAME " HTTP/1.1\r\n"
		"Cookie: session=0123456789ab\r\n\r\n";
	static const char post[] =
		"POST /login HTTP/1.1\r\n"
		"Content-Length: 8\r\n"
		"Content-Type: application/x-www-form-urlencoded\r\n\r\n"
		"pwd=1234";
	int get_waits = 1, get_ok = 1, post_waits = 1, post_ok = 1;

	for (int split = 1; split < 3; split++) {
		session_start(MSS_FULL);
		strcpy(session_id, "0123456789ab");
		client_send(TCP_ACK | TCP_PSH, get, split);
		if (stream_len)
			get_waits = 0;
		client_send(TCP_ACK | TCP_PSH, get + split, (int)strlen(get) - split);
		if (!stream_contains("HTTP/1.1 200 OK\r\n"))
			get_ok = 0;
	}
	CHECK(get_waits, "split GET method: incomplete verb waits for the header");
	CHECK(get_ok, "split GET method: every split inside GET serves the file");

	for (int split = 1; split < 4; split++) {
		login_session_start();
		client_send(TCP_ACK | TCP_PSH, post, split);
		if (stream_len)
			post_waits = 0;
		client_send(TCP_ACK | TCP_PSH, post + split, (int)strlen(post) - split);
		if (!stream_contains("Location: /index.html\r\n"))
			post_ok = 0;
	}
	CHECK(post_waits, "split POST method: incomplete verb waits for the header");
	CHECK(post_ok, "split POST method: every split inside POST completes login");
}

static void scenario_config_upload(void)
{
	static const char expected[] = "hostname upload-test\nip 10.0.0.1\n";
	static const char body[] =
		"--upload-boundary\r\n"
		"Content-Disposition: form-data; name=\"file\"; filename=\"config.txt\"\r\n"
		"Content-Type: text/plain\r\n\r\n"
		"hostname upload-test\nip 10.0.0.1\n"
		"\r\n--upload-boundary--\r\n";
	char request[768];
	int request_len, first_bad_response = -1, first_bad_flash = -1;

	request_len = snprintf(request, sizeof(request),
		"POST /config HTTP/1.1\r\n"
		"Host: sw\r\n"
		"Cookie: session=0123456789ab\r\n"
		"Content-Type: multipart/form-data; boundary=upload-boundary\r\n"
		"Content-Length: %zu\r\n\r\n%s", sizeof(body) - 1, body);
	if (request_len < 0 || request_len >= (int)sizeof(request)) {
		CHECK(0, "multipart/config: test request fits the client buffer");
		return;
	}

	/* The same well-formed request must work in one event and with a split
	 * anywhere in its HTTP header, first multipart delimiter, part headers,
	 * configuration, or closing delimiter. No extra CRLF is added to the body. */
	for (int split = 0; split <= request_len; split++) {
		session_start(MSS_FULL);
		strcpy(session_id, "0123456789ab");
		config_erases = config_writes = 0;
		written_config_len = 0;
		memset(written_config, 0xa5, sizeof(written_config));
		if (split)
			client_send(TCP_ACK | TCP_PSH, request, split);
		if (split < request_len)
			client_send(TCP_ACK | TCP_PSH, request + split, request_len - split);
		if (!stream_contains("HTTP/1.1 200 OK\r\n") && first_bad_response < 0)
			first_bad_response = split;
		if ((config_erases != 1 || config_writes != 1
		     || config_erase_addr != CONFIG_START || config_write_addr != CONFIG_START
		     || written_config_len != sizeof(expected)
		     || memcmp(written_config, expected, sizeof(expected))) && first_bad_flash < 0)
			first_bad_flash = split;
	}
	if (first_bad_response >= 0)
		printf("      multipart/config: first rejected request split at byte %d\n", first_bad_response);
	if (first_bad_flash >= 0)
		printf("      multipart/config: first incorrect flash write at split %d\n", first_bad_flash);
	CHECK(first_bad_response < 0,
	      "multipart/config: complete request and every two-event split return 200");
	CHECK(first_bad_flash < 0,
	      "multipart/config: every split writes the exact configuration and NUL to its sector");
}

/* Requiring octet-stream would leave alternate or absent MIME types buffered
 * as headers forever instead of staging the binary and checking its CRC. */
static void scenario_upload(const char *name, const char *part_type, int split)
{
	static const uint8_t payload[] = { 0x00, 0xff, 'R', '\r', '\n', '-', 0x80, 0x00 };
	static const uint8_t staged[] = { 0x00, 0xff, 'R', '\r', '\n', '-', 0x80, 0x00, 0x00 };
	static const char closing[] = "\r\n--upload-boundary--\r\n";
	char preamble[256], request[512];
	uint32_t saved_flash_size = flash_size;
	int preamble_len, header_len, request_len;

	printf("\n-- upload: %s --\n", name);
	session_start(MSS_FULL);
	strcpy(session_id, "0123456789ab");
	session_timeout = 200;
	last_session_use[0] = 0; /* read_reg_timer() returns zero in this bench. */
	flash_size = 0x100000;
	flash_written_len = 0;
	flash_write_bad = 0;
	reset_calls = 0;

	preamble_len = snprintf(preamble, sizeof(preamble),
		"--upload-boundary\r\n"
		"Content-Disposition: form-data; name=\"file\"; filename=\"firmware.bin\"\r\n"
		"%s\r\n", part_type);
	header_len = snprintf(request, sizeof(request),
		"POST /upload HTTP/1.1\r\nHost: sw\r\n"
		"Cookie: session=0123456789ab\r\n"
		"Content-Type: multipart/form-data; boundary=upload-boundary\r\n"
		"Content-Length: %zu\r\n\r\n%s",
		(size_t)preamble_len + sizeof(payload) + sizeof(closing) - 1, preamble);
	memcpy(request + header_len, payload, sizeof(payload));
	memcpy(request + header_len + sizeof(payload), closing, sizeof(closing) - 1);
	request_len = header_len + sizeof(payload) + sizeof(closing) - 1;
	if (split) {
		/* Cut the part's CRLFCRLF between its final CR and LF. */
		client_send(TCP_ACK | TCP_PSH, request, header_len - 1);
		CHECK(stream_len == 0 && flash_written_len == 0,
		      "upload: incomplete part headers stage nothing and await more data");
		client_send(TCP_ACK | TCP_PSH, request + header_len - 1,
			    request_len - header_len + 1);
	} else {
		client_send(TCP_ACK | TCP_PSH, request, request_len);
	}
	drain(MSS_FULL);

	CHECK(!flash_write_bad && flash_written_len == sizeof(staged) &&
	      !memcmp(flash_written, staged, sizeof(staged)),
	      "upload: exact binary payload plus zero terminator staged at image address");
	CHECK(stream_len >= 12 && !memcmp(stream, "HTTP/1.1 400", 12),
	      "upload: invalid firmware is rejected with HTTP 400");
	CHECK(!uip_conn->appstate.reset_pending && reset_calls == 0,
	      "upload: deliberately invalid CRC never schedules or triggers reset");
	flash_size = saved_flash_size;
}

extern uint32_t uptr;

#define UPLOAD_LEN	600
#define UPLOAD_BOUNDARY	"\r\n--XyZ"
#define UPLOAD_TRAILER	UPLOAD_BOUNDARY "--\r\n"

static int upload_in_two(uint8_t *body, uint16_t body_len, uint16_t split)
{
	uptr = FIRMWARE_UPLOAD_START;
	write_len = 0;
	bindex = 0;
	verify_crc = 0;
	flash_written_len = 0;
	flash_write_bad = 0;
	strcpy((char *)boundary, UPLOAD_BOUNDARY);
	uip_conn = &uip_conns[0];
	uip_conn->appstate.tstate = TSTATE_POST;

	upload_settings.p = body;
	upload_settings.bptr = 0;
	upload_settings.plen = split;
	stream_upload();
	if (uip_conn->appstate.tstate == TSTATE_POST) {
		upload_settings.p = body + split;
		upload_settings.bptr = 0;
		upload_settings.plen = body_len - split;
		stream_upload();
	}
	return uip_conn->appstate.tstate == TSTATE_NONE
		&& uptr == FIRMWARE_UPLOAD_START + UPLOAD_LEN && !flash_write_bad
		&& flash_written_len == UPLOAD_LEN + 1 && !flash_written[UPLOAD_LEN];
}

static int upload_at_end_of_area(uint16_t len)
{
	uint8_t body[FLASH_PAGE_SIZE + 8 + sizeof(UPLOAD_TRAILER)];

	memset(body, 'A', len);
	memcpy(body + len, UPLOAD_TRAILER, sizeof(UPLOAD_TRAILER) - 1);

	flash_written_base = (uint32_t)FIRMWARE_UPLOAD_START * 2 - FLASH_PAGE_SIZE;
	uptr = flash_written_base;
	write_len = 0;
	bindex = 0;
	verify_crc = 0;
	slen = 0;
	flash_written_len = 0;
	flash_write_bad = 0;
	flash_writes_past_area = 0;
	strcpy((char *)boundary, UPLOAD_BOUNDARY);
	uip_conn = &uip_conns[0];
	uip_conn->appstate.tstate = TSTATE_POST;

	upload_settings.p = body;
	upload_settings.bptr = 0;
	upload_settings.plen = len + sizeof(UPLOAD_TRAILER) - 1;
	stream_upload();
	flash_written_base = FIRMWARE_UPLOAD_START;
	return uip_conn->appstate.tstate == TSTATE_NONE && !flash_write_bad;
}

static void scenario_upload_end_of_area(void)
{
	printf("\n-- upload: the end of the image area --\n");

	CHECK(upload_at_end_of_area(FLASH_PAGE_SIZE - 1)
	      && flash_written_len == FLASH_PAGE_SIZE && !flash_writes_past_area,
	      "upload: an image one byte short of the area is staged with its terminator");
	CHECK(upload_at_end_of_area(FLASH_PAGE_SIZE)
	      && flash_written_len == FLASH_PAGE_SIZE && !flash_writes_past_area,
	      "upload: an image that fills the area writes nothing behind it");
	CHECK(upload_at_end_of_area(FLASH_PAGE_SIZE + 1)
	      && flash_written_len == FLASH_PAGE_SIZE && !flash_writes_past_area
	      && slen >= 12 && !memcmp(outbuf, "HTTP/1.1 400", 12),
	      "upload: an image one byte longer than the area is refused, nothing written behind it");
}

static void scenario_upload_cr_before_boundary(void)
{
	uint8_t body[UPLOAD_LEN + sizeof(UPLOAD_TRAILER)];
	uint16_t body_len, split;
	int completed = 0, intact = 0, splits = 0;

	for (uint16_t i = 0; i < UPLOAD_LEN; i++)
		body[i] = pattern(i);
	body[UPLOAD_LEN - 2] = 'x';
	body[UPLOAD_LEN - 1] = '\r';
	body_len = UPLOAD_LEN + sizeof(UPLOAD_TRAILER) - 1;
	memcpy(body + UPLOAD_LEN, UPLOAD_TRAILER, sizeof(UPLOAD_TRAILER) - 1);

	for (split = 0; split <= body_len; split++) {
		splits++;
		if (upload_in_two(body, body_len, split)) {
			completed++;
			if (!memcmp(flash_written, body, UPLOAD_LEN))
				intact++;
		}
	}
	if (verbose)
		printf("      %d of %d splits complete, %d intact\n", completed, splits, intact);

	CHECK(completed == splits,
	      "upload: an image ending in CR still finds the closing boundary");
	CHECK(intact == splits,
	      "upload: the CR and the bytes before it reach the flash unchanged");
}

static int upload_whole_and_split(uint8_t *body, uint16_t body_len)
{
	return upload_in_two(body, body_len, body_len) && !memcmp(flash_written, body, UPLOAD_LEN)
		&& upload_in_two(body, body_len, UPLOAD_LEN) && !memcmp(flash_written, body, UPLOAD_LEN);
}

static void scenario_upload_last_byte(void)
{
	uint8_t body[UPLOAD_LEN + sizeof(UPLOAD_TRAILER)];
	uint16_t body_len = UPLOAD_LEN + sizeof(UPLOAD_TRAILER) - 1;
	int bad = -1;

	for (uint16_t i = 0; i < UPLOAD_LEN; i++)
		body[i] = pattern(i);
	memcpy(body + UPLOAD_LEN, UPLOAD_TRAILER, sizeof(UPLOAD_TRAILER) - 1);
	for (int last = 0; last < 256 && bad < 0; last++) {
		body[UPLOAD_LEN - 1] = last;
		if (!upload_whole_and_split(body, body_len))
			bad = last;
	}
	if (bad >= 0)
		printf("      last byte 0x%02x loses the closing boundary\n", bad);
	CHECK(bad < 0, "upload: the part ends after the payload whatever its last byte");

	body[UPLOAD_LEN - 1] = '\r';
	body[UPLOAD_LEN - 2] = '\r';
	CHECK(upload_whole_and_split(body, body_len), "upload: an even run of CR before the boundary");
	body[UPLOAD_LEN - 3] = '\r';
	CHECK(upload_whole_and_split(body, body_len), "upload: an odd run of CR before the boundary");
}

static void scenario_upload_broken_matches(void)
{
	uint8_t body[UPLOAD_LEN + sizeof(UPLOAD_TRAILER)];
	uint16_t body_len = UPLOAD_LEN + sizeof(UPLOAD_TRAILER) - 1;

	memcpy(body + UPLOAD_LEN, UPLOAD_TRAILER, sizeof(UPLOAD_TRAILER) - 1);
	memset(body, '\r', UPLOAD_LEN);
	CHECK(upload_whole_and_split(body, body_len),
	      "upload: a run of CR longer than a flash page is staged intact");
	for (uint16_t i = 0; i < UPLOAD_LEN; i++)
		body[i] = "\r\n-"[i % 3];
	CHECK(upload_whole_and_split(body, body_len),
	      "upload: repeated partial delimiters are staged as payload");
}

static void scenario_secondary_ipv4(void)
{
	static const uint8_t client_mac[] = {2, 0, 0, 0, 0, 2};
	static const uint8_t alias_ip[] = {192, 168, 10, 7};
	static const uint8_t client_ip[] = {192, 168, 10, 2};
	static const uint8_t arp_header[] = {0, 1, 8, 0, 6, 4, 0, 1};
	uint8_t *arp = uip_buf + UIP_LLH_LEN;
	uip_ipaddr_t primary;
	uip_ipaddr_copy(primary, uip_hostaddr);
	memcpy(uip_secondary_addr, alias_ip, 4);
	memcpy(uip_secondary_mask, (uint8_t[]){255, 255, 255, 0}, 4);
	uip_hostaddr[0] = uip_hostaddr[1] = 0;

	memset(uip_buf, 0, UIP_LLH_LEN + 28);
	memcpy(arp, arp_header, sizeof(arp_header));
	memcpy(arp + 8, client_mac, 6);
	memcpy(arp + 14, client_ip, 4);
	memcpy(arp + 24, alias_ip, 4);
	uip_len = UIP_LLH_LEN + 28;
	uip_arp_arpin();
	arp = uip_buf + RTL_FRAME_DESC_SIZE + 14;
	CHECK(uip_len == 42 && arp[7] == 2 && !memcmp(arp + 14, alias_ip, 4),
	      "secondary IPv4 answers ARP before DHCP assigns a primary address");

	memset(TCPH, 0, 28);
	TCPH->vhl = 0x45;
	TCPH->ttl = 64;
	TCPH->proto = UIP_PROTO_ICMP;
	TCPH->len[1] = 28;
	memcpy(TCPH->srcipaddr, client_ip, 4);
	memcpy(TCPH->destipaddr, alias_ip, 4);
	((uint8_t *)TCPH)[20] = 8;
	uip_len = UIP_LLH_LEN + 28;
	uip_input();
	CHECK(uip_len == 28 && ((uint8_t *)TCPH)[20] == 0 &&
	      !memcmp(TCPH->srcipaddr, alias_ip, 4),
	      "ICMP echo replies use the addressed secondary IP");

	client_subnet = 0xc0a8;
	server_host = 0x0a07;
	/* The client helper uses host 10.2 when the destination is the alias. */
	session_start(SMALL_WINDOW);
	CHECK(cli_rcv_nxt && !memcmp(uip_conns[0].lipaddr, alias_ip, 4),
	      "TCP connects to the alias while primary DHCP is pending");
	memcpy(uip_hostaddr, (uint8_t[]){192, 168, 9, 189}, 4);
	request_file(SMALL_WINDOW);
	CHECK(last_tx_len > 0 && !memcmp(TCPH->srcipaddr, alias_ip, 4),
	      "a pre-existing HTTP connection replies from the alias after DHCP assigns an address");
	uip_conns[0].timer = 0;
	for (int i = 0; i < UIP_RTO_PERIODS && !uip_len; ++i)
		uip_periodic(0);
	CHECK(uip_len > 0 && !memcmp(TCPH->srcipaddr, alias_ip, 4),
	      "HTTP retransmission keeps the secondary source address");

	uip_ipaddr_copy(uip_hostaddr, primary);
	memset(uip_secondary_addr, 0, sizeof(uip_secondary_addr));
	memset(uip_secondary_mask, 0, sizeof(uip_secondary_mask));
	client_subnet = 0x0a00;
	server_host = 0x0001;
}

int main(int argc, char **argv)
{
	if (argc > 1 && !strcmp(argv[1], "-v"))
		verbose = 1;

	printf("== httpd: accounting for the bytes actually sent ==\n");
#ifdef TELNET_CONSOLE
	scenario_telnet_service();
#endif
	scenario_secondary_ipv4();
	scenario_steady_window();
	scenario_request_with_handshake_ack();
	scenario_shrinking_window();
	scenario_growing_window();
	scenario_rexmit_after_shrink();
	scenario_bad_l4_checksum();
	scenario_malformed_tcp_options();
	scenario_oversized_data_offset();
	scenario_mss_zero();
	scenario_urg_inline();
	scenario_urg_get();
	scenario_ip_length_beyond_frame();
	scenario_upload_reset_owner();
	scenario_fragmented_post_header();
	scenario_login_percent_case();
	scenario_split_content_type();
	scenario_udp_shorter_than_its_header();
	scenario_split_header_terminator();
	scenario_header_then_body();
	scenario_header_with_partial_body();
	scenario_post_header_timeout();
	scenario_oversized_post_header();
	scenario_fragmented_missing_content_length();
	scenario_reset_after_ack();
	scenario_fragmented_get_cookie();
	scenario_json_routes();
	scenario_fragmented_get_cookie_value();
	scenario_cookie_with_longer_name();
	scenario_split_get_header_terminator();
	scenario_fragmented_get_without_cookie();
	scenario_http_preconnect();
	scenario_first_login_navigation();
	scenario_post_path_without_separator();
	scenario_factory_reset();
	scenario_get_header_timeout();
	scenario_oversized_get_header();
	scenario_split_method_names();
	scenario_config_upload();
	scenario_upload("octet-stream control", "Content-Type: application/octet-stream\r\n", 0);
	scenario_upload("MacBinary, split part terminator", "Content-Type: application/macbinary\r\n", 1);
	scenario_upload("no part Content-Type", "", 0);
	scenario_upload_cr_before_boundary();
	scenario_upload_last_byte();
	scenario_upload_end_of_area();
	scenario_upload_broken_matches();

	scenario_login_with_valid_cookie_reuses_its_slot();
	scenario_login_without_cookie_replaces_least_recently_used();
	scenario_logout();
	scenario_session_cookie_must_match();
	scenario_dhcp_server();
	scenario_dhcp_settings();
	scenario_dhcp_full_subnet();

	printf("\n%s (%d failure%s)\n",
	       failures ? "BENCH: FAILURES" : "BENCH: ALL PASS",
	       failures, failures == 1 ? "" : "s");
	return failures ? 1 : 0;
}
