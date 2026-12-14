#ifndef __PAGE_IMPL_H__
#define __PAGE_IMPL_H__

#include "stdbool.h"

#define JSONQUOTE(x) #x

extern __code const uint8_t * __code const HTTP_RESPONSE_TXT;
extern __code const uint8_t * __code const HTTP_RESPONSE_JSON;

void byte_to_html(uint8_t val);
void itoa_html(uint8_t v);

void str_code_to_html(__code const char *s);
void bool_to_json(char c);
void json_add_array_string_item(__code const char *item);
void json_add_array_uint_item(uint8_t x);
void char_to_html(char c);

void itoa16_html(uint16_t v);

bool send_counters(uint8_t phys_port);
void send_ports(void);
void send_traffic(bool include_errors);
void send_multicast(void);
bool send_vlan(uint16_t vlan);
void send_basic_info(void);
void send_bandwidth(void);
void send_storm(void);
void send_eee(void);
void send_l2(uint16_t idx);
void send_ping(void) __reentrant;
void send_cabletest(void) __banked;
void send_sfp_modules(void);
void send_dhcp_bindings(void);
void l2_delete(uint16_t idx);
void send_mirror(void);
void send_isolation(void);
void send_config(void) __banked;
#ifdef POE_RTL8238B
void send_poe(void) __banked;
#endif
void send_cmd_log(void) __banked;
void send_lag(void);
void send_stp(void) __banked;
void send_lldp(void);
void send_stp_counters(void) __banked;
void send_acl(void) __banked;
void send_acl_rules(uint8_t idx) __banked __reentrant;
void send_acl_ranges(uint8_t kind) __banked __reentrant;
void send_acl_meters(uint8_t idx) __banked;
void send_acl_fields(void) __banked;
void send_acl_counters(void) __banked;
void send_dot1x(void);
void send_vlanlist(uint16_t start);

/*  Convert only the lower nibble to ascii HEX char.
    For convenience the upper nibble is masked out.
*/
inline char itohex(uint8_t val) {
	// Ignore upper nibble for convenience.
	val &= 0x0f;
	val -= 10;

	// 10 or above
	if ((int8_t)val >= 0)
		val += ('a' - '0' - 10);

	return val + ('0' + 10);
}

#endif
