/* Telnet console based on RTLPlayground/firmware PR #504. */
#ifndef RTLP_HOST_TEST
#include "8051.h"
#endif
#include "stddef.h"
#include "rtl837x_common.h"
#include "cmd_parser.h"
#include "uip.h"
#include "telnetd.h"

#pragma codeseg BANK5
#pragma constseg BANK5

#define TELNET_LOGIN_TICKS (60UL * SYS_TICK_HZ)
#define TELNET_IDLE_TICKS (600UL * SYS_TICK_HZ)
#define TELNET_OUTPUT_SIZE 1024
#define TN_IAC 255
#define TN_DONT 254
#define TN_DO 253
#define TN_WONT 252
#define TN_WILL 251
#define TN_SB 250
#define TN_SE 240
#define TN_ECHO 1
#define TN_SGA 3

enum telnet_input_state {
	TN_DATA, TN_COMMAND, TN_OPTION, TN_SUBNEG, TN_SUBNEG_IAC
};

extern volatile __xdata uint32_t ticks;
extern __xdata char passwd[21];

__xdata uint8_t telnet_enabled;
__xdata uint8_t telnet_capture;
__xdata uint8_t telnet_drop_pending;

struct telnet_session {
	uint32_t last_input;
	uint16_t output_start, output_end, sent;
	uint8_t length, tries, state, option_command;
	uint8_t authenticated, close_after_output, after_cr, overflow;
	uint8_t line[CMD_BUF_SIZE];
	uint8_t output[TELNET_OUTPUT_SIZE];
};

static __xdata struct telnet_session session;

static uint32_t telnet_ticks(void)
{
#ifdef RTLP_HOST_TEST
	return ticks;
#else
	__xdata uint32_t now;
	__bit interrupts_enabled = EA;
	EA = 0;
	now = ticks;
	EA = interrupts_enabled;
	return now;
#endif
}

void telnetd_init(void) __banked
{
	telnet_enabled = 0;
	telnet_capture = 0;
	telnet_drop_pending = 0;
}

void telnet_drop_session(void) __banked
{
	telnet_drop_pending = uip_conn_active(UIP_CONF_TELNET_SLOT);
}

void telnet_set_enabled(uint8_t enabled) __banked
{
	if (enabled == telnet_enabled)
		return;
	telnet_enabled = enabled;
	if (enabled)
		uip_listen(HTONS(TELNET_PORT));
	else {
		uip_unlisten(HTONS(TELNET_PORT));
		telnet_drop_session();
	}
}

static void telnet_byte(uint8_t value)
{
	if (session.output_end < sizeof(session.output))
		session.output[session.output_end++] = value;
}

static void telnet_text(__code const char *s)
{
	while (*s)
		telnet_byte(*s++);
}

static void telnet_option(uint8_t command, __xdata uint8_t option)
{
	telnet_byte(TN_IAC);
	telnet_byte(command);
	telnet_byte(option);
}

void telnet_capture_char(uint8_t c) __banked
{
	/* Reserve space for the truncation notice and prompt. */
	if (session.output_end >= sizeof(session.output) - 32) {
		telnet_capture = 2;
		return;
	}
	if (c == '\n')
		telnet_byte('\r');
	if (c == TN_IAC)
		telnet_byte(TN_IAC);
	telnet_byte(c);
}

static uint8_t telnet_password_ok(void)
{
	uint8_t i = 0;
	if (!passwd[0])
		return 0;
	while (passwd[i] && session.line[i] == (uint8_t)passwd[i])
		++i;
	return !passwd[i] && !session.line[i];
}

static void telnet_line(void)
{
	session.line[session.length] = 0;
	session.length = 0;
	telnet_text("\r\n");
	if (!session.authenticated) {
		if (!session.overflow && telnet_password_ok()) {
			session.authenticated = 1;
			session.last_input = telnet_ticks();
			telnet_text("RTLPlayground console\r\n> ");
		} else if (++session.tries >= 3) {
			telnet_text("Access denied.\r\n");
			session.close_after_output = 1;
		} else {
			telnet_text("Password: ");
		}
		memset(session.line, 0, sizeof(session.line));
	} else if (session.overflow) {
		telnet_text("Command too long.\r\n> ");
	} else if (strstart(session.line, "exit") && session.line[4] == 0) {
		telnet_text("Bye.\r\n");
		session.close_after_output = 1;
	} else {
		telnet_capture = 1;
		execute_commands(session.line);
		if (telnet_capture == 2)
			telnet_text("\r\n[output truncated]\r\n");
		telnet_capture = 0;
		telnet_text("> ");
	}
	session.overflow = 0;
}

static void telnet_input(uint8_t c)
{
	switch (session.state) {
	case TN_COMMAND:
		if (c >= TN_WILL && c <= TN_DONT) {
			session.option_command = c;
			session.state = TN_OPTION;
		} else {
			session.state = c == TN_SB ? TN_SUBNEG : TN_DATA;
		}
		if (c != TN_IAC)
			return;
		break;
	case TN_OPTION:
		if (session.option_command == TN_WILL)
			telnet_option(TN_DONT, c);
		if (session.option_command == TN_DO && c != TN_ECHO && c != TN_SGA)
			telnet_option(TN_WONT, c);
		session.state = TN_DATA;
		return;
	case TN_SUBNEG:
		if (c == TN_IAC)
			session.state = TN_SUBNEG_IAC;
		return;
	case TN_SUBNEG_IAC:
		session.state = c == TN_SE ? TN_DATA : TN_SUBNEG;
		return;
	default:
		if (c == TN_IAC) {
			session.state = TN_COMMAND;
			return;
		}
		break;
	}

	if (session.after_cr) {
		session.after_cr = 0;
		if (c == '\n' || c == 0)
			return;
	}
	if (c == '\r' || c == '\n') {
		session.after_cr = c == '\r';
		telnet_line();
	} else if (c == 8 || c == 127) {
		if (session.length && !session.overflow) {
			--session.length;
			if (session.authenticated)
				telnet_text("\b \b");
		}
	} else if (c >= 32 && !session.overflow) {
		if (session.length == sizeof(session.line) - 1)
			session.overflow = 1;
		else {
			session.line[session.length++] = c;
			if (session.authenticated) {
				if (c == TN_IAC)
					telnet_byte(TN_IAC);
				telnet_byte(c);
			}
		}
	}
}

void telnetd_appcall(void) __banked
{
	if (uip_closed() || uip_aborted() || uip_timedout()) {
		telnet_drop_pending = 0;
		memset(session.line, 0, sizeof(session.line));
		return;
	}
	if (!telnet_enabled || telnet_drop_pending) {
		telnet_drop_pending = 0;
		memset(session.line, 0, sizeof(session.line));
		uip_abort();
		return;
	}
	if (uip_connected()) {
		memset((__xdata uint8_t *)&session, 0, offsetof(struct telnet_session, output));
		session.last_input = telnet_ticks();
		telnet_option(TN_WILL, TN_ECHO);
		telnet_option(TN_WILL, TN_SGA);
		telnet_text("Password: ");
	}

	if (telnet_ticks() - session.last_input >=
	    (session.authenticated ? TELNET_IDLE_TICKS : TELNET_LOGIN_TICKS)) {
		memset(session.line, 0, sizeof(session.line));
		uip_abort();
		return;
	}

	if (uip_acked()) {
		session.output_start += session.sent;
		session.sent = 0;
		if (session.output_start == session.output_end)
			session.output_start = session.output_end = 0;
	}
	if (uip_rexmit()) {
		if (session.sent)
			uip_send(session.output + session.output_start, session.sent);
		return;
	}
	if (uip_newdata() && !session.close_after_output) {
		__xdata const uint8_t * __xdata input = uip_appdata;
		__xdata uint16_t remaining = uip_datalen();
		if (session.authenticated)
			session.last_input = telnet_ticks();
		while (remaining-- && !session.close_after_output && !telnet_drop_pending)
			telnet_input(*input++);
	}
	if (telnet_drop_pending) {
		telnet_drop_pending = 0;
		memset(session.line, 0, sizeof(session.line));
		uip_abort();
		return;
	}
	if (session.sent)
		return;
	session.sent = session.output_end - session.output_start;
	if (session.sent > uip_mss())
		session.sent = uip_mss();
	if (session.sent)
		uip_send(session.output + session.output_start, session.sent);
	else if (session.close_after_output)
		uip_close();
}
