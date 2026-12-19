#ifndef _NTP_H_
#define _NTP_H_

#include "stdint.h"
#include <stdbool.h>
#include "dns.h"

#define NTP_RESOLVE	1

#define NTP_DST_OFF	0
#define NTP_DST_EU	1
#define NTP_DST_US	2

struct uip_udp_conn;

struct ntp_state {
	uint8_t enabled;
	char server[DNS_NAME_LEN];	/* host name or dotted address */
	uint8_t addr[4];	/* address of the server last used */
	uint16_t interval;	/* minutes between two synchronisations */
	int16_t offset;		/* time zone, minutes east of UTC */
	uint8_t dst;		/* NTP_DST_* */
	uint8_t phase;
	uint8_t tries;
	uint8_t synced;
	uint8_t stratum;
	uint32_t utc;		/* seconds since 1970 UTC at the last synchronisation */
	uint32_t at;		/* uptime seconds at the last synchronisation */
	uint32_t next;		/* uptime seconds of the next synchronisation */
	struct timer wait;
	struct uip_udp_conn *conn;
};

extern __xdata struct ntp_state ntp_state;

struct reboot_schedule {
	uint16_t minute;
	uint8_t days; /* Monday is bit 0. Zero disables the schedule. */
};

extern __xdata struct reboot_schedule reboot_schedule;

void ntp_init(void) __banked;
void ntp_start(void) __banked;
void ntp_stop(void) __banked;
void ntp_set_time(uint32_t utc) __banked __reentrant;
void ntp_show(void) __banked __reentrant;
uint32_t ntp_local_time(int16_t *offset) __banked __reentrant;
void ntp_show_time(void) __banked __reentrant;
void ntp_callback(uint16_t lport) __banked __reentrant;
void ntp_parse(void) __banked __reentrant;
void scheduled_reboot_set(uint8_t days, uint16_t minute) __banked __reentrant;
bool scheduled_reboot_due(void) __banked __reentrant;

#endif
