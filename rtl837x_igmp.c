/*
 * RTL837x multicast snooping
 * This code is in the Public Domain
 */

#include "stdint.h"
#include "rtl837x_common.h"
#include "rtl837x_sfr.h"
#include "rtl837x_regs.h"
#include "rtl837x_igmp.h"
#include "rtl837x_port.h"
#include "rtl837x_stp.h"
#include "rtl837x_trap.h"
#include "machine.h"
#include "uip.h"

#pragma codeseg BANK3
#pragma constseg BANK3

extern __code const struct machine machine;
extern __xdata uint8_t sfr_data[4];
extern __xdata struct machine_runtime machine_detected;
__xdata uint8_t mld_enabled;

#define IGMP_ROUTER_VLANS 16
#define IGMP_TIMEOUT 260
#define IGMP_STP_FORWARDING 3
#define IGMP_V3_RECORD_LEN 8

struct igmp_group {
	uint16_t vid;
	uint8_t mac[3]; /* The last 23 bits of 01:00:5e:xx:yy:zz. */
	uint16_t programmed;
	uint16_t lifetime[CPU_LOGICAL_PORT];
};

struct igmp_router {
	uint16_t vid;
	uint16_t ports;
	uint16_t lifetime[CPU_LOGICAL_PORT];
};

struct igmp_static_router {
	uint16_t vid;
	uint16_t ports;
};

static __xdata struct igmp_group groups[IGMP_GROUPS];
static __xdata struct igmp_router routers[IGMP_ROUTER_VLANS];
static __xdata struct igmp_static_router static_routers[IGMP_ROUTER_VLANS];
static __xdata uint16_t mld_router_ports;
static __xdata uint16_t igmp_vid, igmp_vmask;
static __xdata uint8_t igmp_vofs;
static __xdata uint8_t igmp_report;

struct igmp_out {
	uint8_t dst[6];
	uint8_t src[6];
	struct rtl_tag rtl_tag;
	struct vlan_tag vlan_tag;
};

#define IGMP_O ((__xdata struct igmp_out *)&uip_buf[RTL_FRAME_DESC_SIZE])

static void multicast_port_config(void)
{
	__xdata uint32_t config = IGMP_MAX_GROUP | IGMP_PROTOCOL_ENABLE | MLD_V2_FLOOD;
	config |= igmpEnabled ? IGMP_TRAP : IGMP_FLOOD;
	if (!mld_enabled)
		config |= MLD_V1_FLOOD;

	if (mld_enabled && !igmpEnabled)
		reg_bit_set(RTL837X_L2_CTRL, L2_CTRL_LUT_IPMC_HASH);
	else
		reg_bit_clear(RTL837X_L2_CTRL, L2_CTRL_LUT_IPMC_HASH);

	for (__xdata uint8_t port = MACHINE_MIN_PORT; port <= MACHINE_MAX_PORT; port++) {
		if (machine.log_to_phys_port[port] != NOP)
			REG_SET(RTL837X_IGMP_PORT_CFG + ((uint16_t)port << 2), config);
	}
}


static void table_wait(void)
{
	do {
		reg_read_m(RTL837X_TBL_CTRL);
	} while (sfr_data[3] & TBL_EXECUTE);
}

static void group_program(__xdata struct igmp_group *group, uint16_t ports) __reentrant
{
	static __xdata uint16_t address;
	if (group->programmed == ports)
		return;

	table_wait();
	REG_SET(RTL837x_TBL_DATA_0, 0);
	REG_WRITE(RTL837x_TBL_DATA_IN_A, 0x5e, group->mac[0], group->mac[1], group->mac[2]);
	REG_WRITE(RTL837x_TBL_DATA_IN_B,
		  0x20 | (group->vid >> 8) | ((ports & 3) << 6), group->vid, 0x01, 0);
	REG_WRITE(RTL837x_TBL_DATA_IN_C, 0, 0, 0, ports >> 2);
	if (ports) {
		REG_WRITE(RTL837X_TBL_CTRL, 0, 0, TBL_L2_UNICAST, TBL_WRITE | TBL_EXECUTE);
	} else {
		REG_WRITE(RTL837X_TBL_CTRL, 0, 0, TBL_L2_UNICAST, TBL_EXECUTE);
		table_wait();
		reg_read_m(RTL837x_TBL_DATA_0);
		if (sfr_data[2] & 0x10) {
			address = ((uint16_t)(sfr_data[2] & 0xf) << 8) | sfr_data[3];
			REG_SET(RTL837x_TBL_DATA_0, 0x00040000);
			REG_WRITE(RTL837X_TBL_CTRL, address >> 8, address, TBL_L2_UNICAST, TBL_WRITE | TBL_EXECUTE);
		}
	}
	table_wait();
	group->programmed = ports;
}

static __xdata struct igmp_router *router_for(uint16_t vid, uint8_t create)
{
	__xdata struct igmp_router *free_slot = 0;
	for (__xdata uint8_t i = 0; i < IGMP_ROUTER_VLANS; i++) {
		if (routers[i].vid == vid)
			return &routers[i];
		if (!routers[i].vid && !free_slot)
			free_slot = &routers[i];
	}
	if (create && free_slot) {
		free_slot->vid = vid;
		return free_slot;
	}
	return 0;
}

static __xdata struct igmp_static_router *static_router_for(__xdata uint16_t vid)
{
	for (__xdata uint8_t i = 0; i < IGMP_ROUTER_VLANS; i++)
		if (static_routers[i].vid == vid)
			return &static_routers[i];
	return 0;
}

static uint16_t configured_router_ports(__xdata uint16_t vid)
{
	__xdata struct igmp_static_router *router = static_router_for(vid);
	return router ? router->ports : 0;
}

static uint16_t learned_router_ports(__xdata uint16_t vid)
{
	__xdata struct igmp_router *router = router_for(vid, 0);
	return router ? router->ports : 0;
}

static uint16_t active_ports(void)
{
	__xdata uint16_t ports = port_link_mask();
	for (uint8_t p = MACHINE_MIN_PORT; stp_enabled && p <= MACHINE_MAX_PORT; p++)
		if (stp_port_state(p) != IGMP_STP_FORWARDING)
			ports &= ~PORT_BIT(p);
	return ports;
}

static uint16_t age_ports(__xdata uint16_t *lifetime, uint16_t active)
{
	__xdata uint16_t ports = 0;
	for (uint8_t p = MACHINE_MIN_PORT; p <= MACHINE_MAX_PORT; p++) {
		if (!(active & PORT_BIT(p)))
			lifetime[p] = 0;
		else if (lifetime[p] && --lifetime[p])
			ports |= PORT_BIT(p);
	}
	return ports;
}

static void group_sync(__xdata struct igmp_group *group, uint16_t members) __reentrant
{
	static __xdata uint16_t ports;
	ports = members ? configured_router_ports(group->vid) : 0;
	if (ports) {
		if (vlan_get(group->vid) || !(sfr_data[0] & 0x02))
			ports = 0;
		else {
			ports &= ((uint16_t)(sfr_data[2] & 3) << 8) | sfr_data[3];
			ports &= active_ports();
		}
	}
	ports |= learned_router_ports(group->vid);
	group_program(group, members && ports ? (members | ports) : 0);
}

static uint16_t group_members(__xdata const struct igmp_group *group)
{
	__xdata uint16_t members = 0;
	for (uint8_t port = MACHINE_MIN_PORT; port <= MACHINE_MAX_PORT; port++)
		if (group->lifetime[port])
			members |= PORT_BIT(port);
	return members;
}

static void router_changed(__xdata uint16_t vid)
{
	for (__xdata uint8_t i = 0; i < IGMP_GROUPS; i++)
		if (groups[i].vid == vid)
			group_sync(&groups[i], group_members(&groups[i]));
}

uint8_t igmp_static_router_set(__xdata uint16_t vid, __xdata uint16_t ports) __banked
{
	// Keep the saved pointer in external RAM across the table lookup.
	static __xdata struct igmp_static_router *__xdata router;
	if (!vid || vid >= 4095)
		return 0;
	router = static_router_for(vid);
	if (!router && ports)
		router = static_router_for(0);
	if (!router)
		return !ports;
	if (router->ports != ports) {
		router->vid = ports ? vid : 0;
		router->ports = ports;
		router_changed(vid);
	}
	return 1;
}

static void print_router_ports(__xdata uint16_t ports)
{
	for (__xdata uint8_t p = MACHINE_MIN_PORT; p <= MACHINE_MAX_PORT; p++) {
		if ((ports & PORT_BIT(p)) && machine.log_to_phys_port[p] != NOP) {
			write_char(' ');
			print_phys_port(p);
		}
	}
}

void igmp_static_router_show(void) __banked
{
	for (__xdata uint8_t i = 0; i < IGMP_ROUTER_VLANS; i++) {
		if (static_routers[i].vid) {
			itoa_short(static_routers[i].vid);
			print_router_ports(static_routers[i].ports);
			write_char('\n');
		}
	}
}

void igmp_tick(void) __banked
{
	static __xdata uint16_t active;

	active = active_ports();
	for (__xdata uint8_t i = 0; i < IGMP_ROUTER_VLANS; i++) {
		if (routers[i].vid) {
			routers[i].ports = age_ports(routers[i].lifetime, active);
			if (!routers[i].ports)
				routers[i].vid = 0;
		}
	}
	for (__xdata uint8_t i = 0; i < IGMP_GROUPS; i++) {
		if (groups[i].vid) {
			__xdata uint16_t members = age_ports(groups[i].lifetime, active);
			group_sync(&groups[i], members);
			if (!members)
				groups[i].vid = 0;
		}
	}
}

void igmp_vlan_changed(__xdata uint16_t vid) __banked
{
	__xdata struct igmp_router *router;
	if (!igmpEnabled)
		return;
	router = router_for(vid, 0);
	if (router)
		memset((__xdata uint8_t *)router, 0, sizeof(*router));
	for (__xdata uint8_t i = 0; i < IGMP_GROUPS; i++) {
		if (groups[i].vid != vid)
			continue;
		group_program(&groups[i], 0);
		memset((__xdata uint8_t *)&groups[i], 0, sizeof(groups[i]));
	}
}

void igmp_setup(void) __banked
{
	__xdata uint16_t mask = machine_detected.isRTL8373 ? PMASK_9 : PMASK_6;
	if (igmpEnabled) {
		for (__xdata uint8_t i = 0; i < IGMP_GROUPS; i++)
			group_program(&groups[i], 0);
		memset((__xdata uint8_t *)groups, 0, sizeof(groups));
		memset((__xdata uint8_t *)routers, 0, sizeof(routers));
	}
	igmpEnabled = 0;
	REG_SET(RTL837X_IPV4_PORT_MC_LM_ACT, LOOKUP_MISS_FLOOD);
	REG_SET(RTL837X_IPV6_PORT_MC_LM_ACT, LOOKUP_MISS_FLOOD);
	REG_SET(RTL837X_IPV4_UNKN_MC_FLD_PMSK, mask);
	REG_SET(RTL837X_IPV6_UNKN_MC_FLD_PMSK, mask);
	multicast_port_config();
}

void igmp_enable(void) __banked
{
	igmpEnabled = 1;
	REG_SET(RTL837X_IGMP_TRAP_CFG, IGMP_CPU_PORT | IGMP_TRAP_PRIORITY);
	multicast_port_config();
}

static void mld_router_update(void)
{
	__xdata uint16_t ports = mld_enabled ? mld_router_ports : 0;
	reg_read_m(RTL837X_IGMP_ROUTER_PORT);
	sfr_data[2] = (sfr_data[2] & 0xfc) | (ports >> 8);
	sfr_data[3] = ports;
	reg_write_m(RTL837X_IGMP_ROUTER_PORT);
}

void mld_router_set(__xdata uint16_t ports) __banked
{
	mld_router_ports = ports;
	if (mld_enabled)
		mld_router_update();
}

void mld_router_show(void) __banked
{
	print_string("ports");
	print_router_ports(mld_router_ports);
	write_char('\n');
}

void mld_set(uint8_t enabled) __banked
{
	if (mld_enabled == enabled)
		return;
	mld_enabled = enabled;
	multicast_port_config();
	if (enabled) {
		/* Allow dynamic router-port learning without changing the static mask. */
		uint16_t ports = machine_detected.isRTL8373 ? PMASK_9 : PMASK_6;
		reg_read_m(RTL837X_IGMP_ROUTER_PORT);
		sfr_data[0] = (sfr_data[0] & 0xfc) | (ports >> 8);
		sfr_data[1] = ports;
		reg_write_m(RTL837X_IGMP_ROUTER_PORT);
		mld_router_update();

		/* The RTL8373 SDK routes ASIC-handled reports to multicast routers. */
		reg_read_m(RTL837X_IGMP_CTRL);
		sfr_data[2] = (sfr_data[2] & 0x3f) | 0x40;
		reg_write_m(RTL837X_IGMP_CTRL);
		reg_bit_set(RTL837X_IGMP_CTRL, IGMP_MLD_ENABLE);
	} else {
		reg_bit_clear(RTL837X_IGMP_CTRL, IGMP_MLD_ENABLE);
		mld_router_update();
	}
}


uint8_t igmp_group_read(uint8_t index, __xdata struct igmp_group_state * __xdata state) __banked
{
	__xdata const struct igmp_group * __xdata group;
	if (!igmpEnabled || index >= IGMP_GROUPS)
		return 0;
	group = &groups[index];
	if (!group->vid)
		return 0;
	state->vid = group->vid;
	memcpy(state->mac, group->mac, sizeof(state->mac));
	state->members = group_members(group);
	state->forwarding = group->programmed;
	return 1;
}

void igmp_show(void) __banked
{
	if (!igmpEnabled) {
		print_string("IGMP off\n");
		return;
	}
	for (uint8_t i = MACHINE_MIN_PORT; i <= MACHINE_MAX_PORT; i++) {
		write_char('0' + i); write_char(':');
		reg_read_m(RTL837X_IGMP_PORT_CFG + (i << 2));
		print_sfr_data();
		write_char('\n');
	}
	for (__xdata uint8_t i = 0; i < IGMP_GROUPS; i++) {
		__xdata const struct igmp_group *group = &groups[i];
		if (!group->vid)
			continue;
		print_string("VLAN ");
		itoa_short(group->vid);
		print_string(" 01:00:5e");
		for (uint8_t j = 0; j < 3; j++) {
			write_char(':');
			print_byte(group->mac[j]);
		}
		print_string(" members");
		print_router_ports(group_members(group));
		print_string(" forwarding");
		print_router_ports(group->programmed);
		write_char('\n');
	}
}



static void learn_group(__xdata uint8_t *ip, uint8_t port) __reentrant
{
	__xdata struct igmp_group *group = 0;
	uint8_t mac = ip[1] & 0x7f;

	/* Keep link-local groups and all MACs that alias them on VLAN flooding. */
	if ((ip[0] & 0xf0) != 0xe0 || (!mac && !ip[2]))
		return;

	for (uint8_t i = 0; i < IGMP_GROUPS; i++) {
		if (groups[i].vid == igmp_vid && groups[i].mac[0] == mac &&
		    groups[i].mac[1] == ip[2] && groups[i].mac[2] == ip[3]) {
			group = &groups[i];
			break;
		}
		if (!groups[i].vid && !group)
			group = &groups[i];
	}
	if (!group)
		return;
	group->vid = igmp_vid;
	group->mac[0] = mac;
	group->mac[1] = ip[2];
	group->mac[2] = ip[3];
	group->lifetime[port] = IGMP_TIMEOUT;
	group_sync(group, group_members(group));
}

static void snoop_report(uint8_t port, __xdata uint8_t *body, uint16_t length) __reentrant
{
	static __xdata uint16_t records, sources, words;
	uint8_t type = body[0];

	if (type == IGMP_V1_REPORT || type == IGMP_V2_REPORT)
		learn_group(body + 4, port);
	if (type != IGMP_V3_REPORT)
		return;

	/* Shared links and aliased groups can still have listeners after a Leave. */
	records = ((uint16_t)body[6] << 8) | body[7];
	body += 8;
	length -= 8;
	while (records-- && length >= IGMP_V3_RECORD_LEN) {
		type = body[0];
		sources = ((uint16_t)body[2] << 8) | body[3];
		words = (length - IGMP_V3_RECORD_LEN) >> 2;
		if (sources > words || body[1] > words - sources)
			break;
		if (type == IGMP_V3_IS_EXCLUDE || type == IGMP_V3_TO_EXCLUDE ||
		    ((type == IGMP_V3_IS_INCLUDE || type == IGMP_V3_TO_INCLUDE || type == IGMP_V3_ALLOW_NEW) && sources))
			learn_group(body + 4, port);

		words = IGMP_V3_RECORD_LEN + ((sources + body[1]) << 2);
		body += words;
		length -= words;
	}
}

static void learn_router(uint8_t port, uint16_t active) __reentrant
{
	__xdata struct igmp_router *router = router_for(igmp_vid, 1);
	static __xdata uint8_t lag;
	static __xdata uint16_t ports, previous;
	if (!router)
		return;
	lag = port_lag_of(port);
	ports = (lag == PORT_LAG_NONE ? PORT_BIT(port) : port_lag_members_get(lag)) & active & igmp_vmask;
	previous = router->ports;
	for (uint8_t p = MACHINE_MIN_PORT; p <= MACHINE_MAX_PORT; p++)
		if (ports & PORT_BIT(p))
			router->lifetime[p] = IGMP_TIMEOUT;
	router->ports |= ports;
	if (previous != router->ports)
		router_changed(igmp_vid);
}

static void igmp_forward(uint8_t port, uint16_t active) __reentrant
{
	static __xdata uint16_t i;
	uint16_t pmask = machine_detected.isRTL8373 ? PMASK_9 : PMASK_6;
	static __xdata uint16_t m;
	static __xdata uint8_t lag;

	lag = port_lag_of(port);
	pmask &= active & igmp_vmask & port_isolation_get(port) &
		 ~(lag == PORT_LAG_NONE ? PORT_BIT(port) : port_lag_members_get(lag));
	if (igmp_report) {
		m = learned_router_ports(igmp_vid) | configured_router_ports(igmp_vid);
		if (m & active & igmp_vmask)
			pmask &= m;
	}
	for (lag = 0; lag < 4; lag++) {
		m = port_lag_members_get(lag);
		i = m & pmask;
		pmask &= ~m | (i & -i);
	}
	if (!pmask) {
		uip_len = 0;
		return;
	}
	if (igmp_vofs) {
		for (i = uip_len; i--;)
			uip_buf[i + RTL_FRAME_DESC_SIZE] = uip_buf[i];
	} else {
		for (i = uip_len; i-- > TRAP_RX_HDR_SIZE;)
			uip_buf[i + RTL_FRAME_DESC_SIZE + VLAN_TAG_SIZE] = uip_buf[i];
		for (i = TRAP_RX_HDR_SIZE; i--;)
			uip_buf[i + RTL_FRAME_DESC_SIZE] = uip_buf[i];
	}

	IGMP_O->rtl_tag.tag = HTONS(RTL_FRAME_TAG_ID);
	IGMP_O->rtl_tag.version = RTL_FRAME_TAG_VERSION;
	IGMP_O->rtl_tag.reason = 0x00;
	IGMP_O->rtl_tag.flags = HTONS(RTL_TAG_LEARN_DIS);
	IGMP_O->rtl_tag.pmask = HTONS(pmask);
	if (!igmp_vofs) {
		IGMP_O->vlan_tag.svlan = HTONS(0x8100);
		IGMP_O->vlan_tag.vlan = HTONS(igmp_vid);
		uip_len += VLAN_TAG_SIZE;
	}
}



static uint8_t valid_checksum(const __xdata uint8_t *body, uint16_t length) __reentrant
{
	uint32_t sum = 0;
	while (length >= 2) {
		sum += ((uint16_t)body[0] << 8) | body[1];
		body += 2;
		length -= 2;
	}
	if (length)
		sum += (uint16_t)body[0] << 8;
	sum = (sum & 0xffff) + (sum >> 16);
	return ((uint16_t)sum + (uint16_t)(sum >> 16)) == 0xffff;
}

uint8_t igmp_packet_handler(void) __banked __reentrant
{
	static __xdata uint8_t port, ihl;
	static __xdata uint16_t vid, length, header, active;
	static __xdata uint8_t * __xdata ip;
	static __xdata uint8_t * __xdata body;

	if (uip_len < TRAP_RX_HDR_SIZE + 2)
		goto drop;
	header = TRAP_RX_BODY();
	if (uip_len < header + 22)
		goto drop;
	ip = &uip_buf[header + 2];
	if (uip_buf[header] != 0x08 || uip_buf[header + 1] || ip[9] != IGMP_PROTO)
		return 0;

	igmp_vofs = header - TRAP_RX_HDR_SIZE;
	ihl = (ip[0] & 0xf) << 2;
	length = ((uint16_t)ip[2] << 8) | ip[3];
	if ((ip[0] >> 4) != 4 || ihl < 20 || length < ihl + 8 ||
	    length > uip_len - header - 2 || (ip[6] & 0x3f) || ip[7] ||
	    uip_len > UIP_CONF_BUFFER_ALLOC_SIZE - RTL_FRAME_DESC_SIZE - VLAN_TAG_SIZE + igmp_vofs)
		goto drop;
	body = ip + ihl;
	length -= ihl;
	if (!valid_checksum(body, length))
		goto drop;

	port = uip_buf[TRAP_RX_HDR_SIZE - 1] & 0xf;
	if (!MACHINE_PORT_VALID(port))
		goto drop;
	active = active_ports();
	if (!(active & PORT_BIT(port)))
		goto drop;

	igmp_vid = port_pvid_get(port);
	if (igmp_vofs) {
		vid = ((uint16_t)(uip_buf[TRAP_RX_HDR_SIZE + 2] & 0x0f) << 8) | uip_buf[TRAP_RX_HDR_SIZE + 3];
		if (vid)
			igmp_vid = vid;
		uip_buf[TRAP_RX_HDR_SIZE + 2] = (uip_buf[TRAP_RX_HDR_SIZE + 2] & 0xf0) | (igmp_vid >> 8);
		uip_buf[TRAP_RX_HDR_SIZE + 3] = igmp_vid;
	}
	if (!igmp_vid || vlan_get(igmp_vid) || !(sfr_data[0] & 0x02))
		goto drop;
	igmp_vmask = ((uint16_t)(sfr_data[2] & 3) << 8) | sfr_data[3];
	if (!(igmp_vmask & PORT_BIT(port)))
		goto drop;

	igmp_report = body[0] == IGMP_V1_REPORT || body[0] == IGMP_V2_REPORT ||
		      body[0] == IGMP_V2_LEAVE || body[0] == IGMP_V3_REPORT;
	if (body[0] == IGMP_QUERY)
		learn_router(port, active);
	else if (igmp_report)
		snoop_report(port, body, length);
	igmp_forward(port, active);
	return 1;
drop:
	uip_len = 0;
	return 1;
}
