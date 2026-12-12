#ifndef _RTL837X_IGMP_H_
#define _RTL837X_IGMP_H_

#include "stdint.h"

#define IGMP_PROTO		2
#define IGMP_QUERY		0x11
#define IGMP_V1_REPORT		0x12
#define IGMP_V2_REPORT		0x16
#define IGMP_V2_LEAVE		0x17
#define IGMP_V3_REPORT		0x22
#define IGMP_V3_IS_INCLUDE	1
#define IGMP_V3_IS_EXCLUDE	2
#define IGMP_V3_TO_INCLUDE	3
#define IGMP_V3_TO_EXCLUDE	4
#define IGMP_V3_ALLOW_NEW	5

extern __xdata uint8_t igmpEnabled;
extern __xdata uint8_t mld_enabled;

void mld_set(uint8_t enabled) __banked;
void mld_router_set(__xdata uint16_t ports) __banked;
void mld_router_show(void) __banked;
void igmp_setup(void) __banked;
void igmp_enable(void) __banked;
uint8_t igmp_static_router_set(__xdata uint16_t vid, __xdata uint16_t ports) __banked;
void igmp_static_router_show(void) __banked;
void igmp_tick(void) __banked;
void igmp_vlan_changed(__xdata uint16_t vid) __banked;
uint8_t igmp_packet_handler(void) __banked __reentrant;
void igmp_show(void) __banked;

#endif
