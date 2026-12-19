/*
 * SNTP client and local time for the RTL837x platform
 * This code is in the Public Domain
 */

#include "stdint.h"
#include "rtl837x_common.h"
#include "rtl837x_regs.h"
#include "cmd_parser.h"
#include "uip/uip.h"
#include "dhcp.h"
#include "dns.h"
#include "ntp.h"
#include "ping.h"

#pragma codeseg BANK3
#pragma constseg BANK3

#define NTP_PORT	123
#define NTP_TRIES	3
#define NTP_TIMEOUT	(3 * SYS_TICK_HZ)
#define NTP_RETRY	30
#define NTP_UNIX_EPOCH	2208988800UL

#define NTP_IDLE	0
#define NTP_SEND	2
#define NTP_WAIT	3

extern __xdata uint8_t sfr_data[4];
extern __xdata struct dhcp_state dhcp_state;

__xdata struct ntp_state ntp_state;
__xdata struct reboot_schedule reboot_schedule;
static __xdata uint32_t reboot_last_utc;
__xdata uip_ipaddr_t ntp_ip;
__xdata uint32_t ntp_now;
__xdata uint32_t ntp_t;
__xdata uint16_t ntp_year;
__xdata uint8_t  ntp_mon, ntp_mday, ntp_hour, ntp_min, ntp_sec, ntp_wday, ntp_mlen;

/* days in each month of a common year */
static __code const uint8_t ntp_mdays[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

static __code const char ntp_default_server[] = "ntp.aliyun.com";


static uint32_t ntp_uptime(void) __reentrant
{
	reg_read_m(RTL837X_REG_SEC_COUNTER);
	((__xdata uint8_t *)&ntp_now)[0] = sfr_data[3];
	((__xdata uint8_t *)&ntp_now)[1] = sfr_data[2];
	((__xdata uint8_t *)&ntp_now)[2] = sfr_data[1];
	((__xdata uint8_t *)&ntp_now)[3] = sfr_data[0];
	return ntp_now;
}


static uint8_t ntp_divmod(uint8_t d) __reentrant
{
	uint8_t i, r = 0;

	for (i = 0; i < 32; i++) {
		r = (r << 1) | (((uint8_t *)&ntp_t)[3] >> 7);
		ntp_t <<= 1;
		if (r >= d) {
			r -= d;
			ntp_t |= 1;
		}
	}
	return r;
}


static uint8_t ntp_leap(uint16_t y) __reentrant
{
	return !(y % 4) && ((y % 100) || !(y % 400));
}


static void ntp_split(uint32_t t) __reentrant
{
	uint16_t days;

	ntp_t = t;
	ntp_sec = ntp_divmod(60);
	ntp_min = ntp_divmod(60);
	ntp_hour = ntp_divmod(24);
	days = ntp_t;
	ntp_wday = (days + 4) % 7;
	for (ntp_year = 1970; days >= 365 + ntp_leap(ntp_year); ntp_year++)
		days -= 365 + ntp_leap(ntp_year);
	for (ntp_mon = 1; ; ntp_mon++) {
		ntp_mlen = ntp_mdays[ntp_mon - 1] + (ntp_mon == 2 && ntp_leap(ntp_year));
		if (days < ntp_mlen)
			break;
		days -= ntp_mlen;
	}
	ntp_mday = days + 1;
}


static uint8_t ntp_sunday(uint8_t n) __reentrant
{
	uint8_t first = (uint16_t)(ntp_wday + 36 - ntp_mday) % 7U;

	first = 1 + (uint16_t)(7 - first) % 7U;
	if (n)
		return first + 7 * (n - 1);
	return first + 7 * ((uint16_t)(ntp_mlen - first) / 7U);
}


static uint8_t ntp_in_dst(uint8_t sm, uint8_t sn, uint8_t sh, uint8_t em, uint8_t en, uint8_t eh) __reentrant
{
	uint8_t day;

	if (ntp_mon < sm || ntp_mon > em)
		return 0;
	if (ntp_mon > sm && ntp_mon < em)
		return 1;
	if (ntp_mon == sm) {
		day = ntp_sunday(sn);
		return ntp_mday > day || (ntp_mday == day && ntp_hour >= sh);
	}
	day = ntp_sunday(en);
	return ntp_mday < day || (ntp_mday == day && ntp_hour < eh);
}


static void ntp_print2(uint8_t v) __reentrant
{
	write_char('0' + v / 10);
	write_char('0' + v % 10);
}


static void ntp_print_offset(int16_t off) __reentrant
{
	uint16_t a = off < 0 ? -off : off;

	write_char(off < 0 ? '-' : '+');
	ntp_print2(a / 60);
	write_char(':');
	ntp_print2(a % 60);
}


static void ntp_connect(__xdata uint8_t *a) __reentrant
{
	if (ntp_state.conn)
		uip_udp_remove(ntp_state.conn);
	uip_ipaddr(ntp_ip, a[0], a[1], a[2], a[3]);
	ntp_state.conn = uip_udp_new(&ntp_ip, HTONS(NTP_PORT));
	if (!ntp_state.conn)
		print_string("NTP: no free UDP connection\n");
}


static void ntp_retry(void) __reentrant
{
	ntp_state.phase = NTP_IDLE;
	ntp_state.next = ntp_uptime() + NTP_RETRY;
}


static void ntp_request(void) __reentrant
{
	__xdata uint8_t *p = (__xdata uint8_t *)uip_appdata;
	uint8_t i;

	for (i = 1; i < 48; i++)
		p[i] = 0;
	p[0] = 0x23;
	uip_udp_send(48);
}


static void ntp_receive(void) __reentrant
{
	__xdata uint8_t *p = (__xdata uint8_t *)uip_appdata;

	if (ntp_state.phase != NTP_WAIT || uip_datalen() < 48)
		return;
	if ((p[0] & 7) != 4 || (p[0] & 0xc0) == 0xc0 || !p[1] || p[1] > 15) {
		ntp_retry();
		return;
	}
	((__xdata uint8_t *)&ntp_state.utc)[0] = p[43];
	((__xdata uint8_t *)&ntp_state.utc)[1] = p[42];
	((__xdata uint8_t *)&ntp_state.utc)[2] = p[41];
	((__xdata uint8_t *)&ntp_state.utc)[3] = p[40];
	ntp_state.utc -= NTP_UNIX_EPOCH;
	ntp_state.at = ntp_uptime();
	ntp_state.stratum = p[1];
	if (!ntp_state.synced) {
		ntp_state.synced = 1;
		print_string("NTP: time set from ");
		print_ip(ntp_state.addr);
		write_char('\n');
	}
	ntp_state.phase = NTP_IDLE;
	ntp_state.next = ntp_state.at + (uint32_t)ntp_state.interval * 60;
}


void ntp_init(void) __banked
{
	for (ntp_mon = 0; ntp_mon < sizeof(ntp_default_server); ntp_mon++)
		ntp_state.server[ntp_mon] = ntp_default_server[ntp_mon];
	ntp_state.enabled = 1;
	ntp_state.interval = 60;
	ntp_state.offset = 8 * 60;
	ntp_state.dst = NTP_DST_OFF;
	ntp_state.phase = NTP_IDLE;
	ntp_state.synced = 0;
	ntp_state.conn = 0;
	scheduled_reboot_set(0, 0);
}


void ntp_start(void) __banked
{
	ntp_state.enabled = 1;
	ntp_state.phase = NTP_IDLE;
	ntp_state.next = 0;
	ntp_state.addr[0] = ntp_state.addr[1] = ntp_state.addr[2] = ntp_state.addr[3] = 0;
	ntp_connect(ntp_state.addr);
}


void ntp_stop(void) __banked
{
	ntp_state.enabled = 0;
	if (ntp_state.conn) {
		uip_udp_remove(ntp_state.conn);
		ntp_state.conn = 0;
	}
}


void ntp_set_time(uint32_t utc) __banked __reentrant
{
	ntp_state.utc = utc;
	ntp_state.at = ntp_uptime();
	ntp_state.stratum = 0;
	ntp_state.synced = 1;
	reboot_last_utc = 0;
}


static int16_t ntp_local_offset(uint32_t utc) __reentrant
{
	int16_t off = ntp_state.offset;
	uint8_t dst = 0;

	if (ntp_state.dst == NTP_DST_EU) {
		ntp_split(utc);
		dst = ntp_in_dst(3, 0, 1, 10, 0, 1);
	} else if (ntp_state.dst == NTP_DST_US) {
		ntp_split(utc + (int32_t)off * 60);
		dst = ntp_in_dst(3, 2, 2, 11, 1, 1);
	}
	return dst ? off + 60 : off;
}


uint32_t ntp_local_time(int16_t *offset) __banked __reentrant
{
	uint32_t utc = ntp_state.utc + (ntp_uptime() - ntp_state.at);
	int16_t local_offset = ntp_local_offset(utc);

	if (offset)
		*offset = local_offset;
	return utc + (int32_t)local_offset * 60;
}

void scheduled_reboot_set(uint8_t days, uint16_t minute) __banked __reentrant
{
	reboot_schedule.days = days;
	reboot_schedule.minute = minute;
	reboot_last_utc = 0;
}

bool scheduled_reboot_due(void) __banked __reentrant
{
	if (!reboot_schedule.days || !ntp_state.synced)
		return false;

	uint32_t utc = ntp_state.utc + (ntp_uptime() - ntp_state.at);
	uint32_t previous = reboot_last_utc;
	reboot_last_utc = utc;
	/* Require a normal tick before acting on a newly set or corrected clock. */
	if (!previous || utc - previous != 1)
		return false;

	ntp_t = utc;
	if (ntp_divmod(60))
		return false;
	uint32_t utc_minute = ntp_t;
	int16_t offset = ntp_local_offset(utc);
	int32_t local_minute = (int32_t)utc_minute + offset;
	if (local_minute < 0 || (uint32_t)local_minute % 1440 != reboot_schedule.minute)
		return false;

	/* Jan 1, 1970 was Thursday. Skip the repeated hour when DST ends. */
	uint8_t weekday = ((uint32_t)local_minute / 1440 + 3) % 7;
	return (reboot_schedule.days & (1u << weekday)) &&
		(ntp_state.dst == NTP_DST_OFF || utc < 3600 ||
		 offset >= ntp_local_offset(utc - 3600));
}


void ntp_show_time(void) __banked __reentrant
{
	if (!ntp_state.synced) {
		print_string("Time not synchronised\n");
		return;
	}
	int16_t off;
	ntp_split(ntp_local_time(&off));
	print_string("Time ");
	itoa_short(ntp_year);
	write_char('-');
	ntp_print2(ntp_mon);
	write_char('-');
	ntp_print2(ntp_mday);
	write_char(' ');
	ntp_print2(ntp_hour);
	write_char(':');
	ntp_print2(ntp_min);
	write_char(':');
	ntp_print2(ntp_sec);
	print_string(" UTC");
	ntp_print_offset(off);
	print_string(off != ntp_state.offset ? " DST, synchronised " : ", synchronised ");
	ntp_t = ntp_uptime() - ntp_state.at;
	ntp_divmod(60);
	itoa_short(ntp_t);
	if (ntp_state.stratum) {
		print_string(" min ago, stratum ");
		itoa_short(ntp_state.stratum);
		write_char('\n');
	} else {
		print_string(" min ago, manual\n");
	}
}


void ntp_show(void) __banked __reentrant
{
	int16_t off = ntp_state.offset;

	print_string(ntp_state.enabled ? "NTP on, server " : "NTP off, server ");
	print_string_x(ntp_state.server);
	print_string(", address ");
	print_ip(ntp_state.addr);
	print_string(", interval ");
	itoa_short(ntp_state.interval);
	print_string(" min, timezone ");
	ntp_print_offset(off);
	print_string(ntp_state.dst == NTP_DST_EU ? ", dst eu\n" : ntp_state.dst == NTP_DST_US ? ", dst us\n" : ", dst off\n");
	ntp_show_time();
}


void ntp_callback(uint16_t lport) __banked __reentrant
{
	if (!ntp_state.conn || lport != ntp_state.conn->lport)
		return;
	if (uip_newdata()) {
		ntp_receive();
		return;
	}
	switch (ntp_state.phase) {
	case NTP_IDLE:
		/* Wait for DHCP to apply the address, gateway, and resolver. */
		if ((dhcp_state.state != DHCP_OFF && dhcp_state.state != DHCP_LEASING)
		    || (!uip_hostaddr[0] && !uip_hostaddr[1])
		    || ntp_uptime() < ntp_state.next || dns_state.status == DNS_PENDING
		    || ping_result.status == PING_RESOLVING)
			return;
		memcpy(dns_state.name, ntp_state.server, DNS_NAME_LEN);
		dns_state.verbose = 0;
		dns_lookup();
		ntp_state.phase = NTP_RESOLVE;
		return;
	case NTP_RESOLVE:
		if (dns_state.status == DNS_PENDING)
			return;
		if (dns_state.status != DNS_DONE) {
			ntp_retry();
			return;
		}
		memcpy(ntp_state.addr, dns_state.addr, 4);
		ntp_state.tries = 0;
		ntp_state.phase = NTP_SEND;
		ntp_connect(ntp_state.addr);
		return;
	case NTP_SEND:
		timer_set(&ntp_state.wait, NTP_TIMEOUT);
		ntp_state.phase = NTP_WAIT;
		ntp_request();
		return;
	case NTP_WAIT:
		if (!timer_expired(&ntp_state.wait))
			return;
		if (++ntp_state.tries < NTP_TRIES)
			ntp_state.phase = NTP_SEND;
		else
			ntp_retry();
	}
}
