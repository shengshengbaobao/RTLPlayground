#include "stdint.h"
#include "stddef.h"
#include "stdio.h"
#include "string.h"

#include "rtl837x_common.h"
#include "machine.h"
#include "uip.h"
#include "rtl837x_regs.h"
#include "rtl837x_igmp.h"
#include "rtl837x_port.h"

uint8_t uip_buf[UIP_CONF_BUFFER_ALLOC_SIZE];
uint16_t uip_len;
const struct machine machine = { .log_to_phys_port = {5, 1, 2, 3, 4, 6, 7, 8, 9} };
struct machine_runtime machine_detected = { .isRTL8373 = 1 };
uint8_t igmpEnabled;
uint8_t cpuPort = CPU_LOGICAL_PORT;
uint8_t sfr_data[4];
volatile uint8_t SFR_DATA_24, SFR_DATA_16, SFR_DATA_8, SFR_DATA_0;

static int verbose = 0;
void print_string(const char *s) { if (verbose) fputs(s, stdout); }
void print_byte(uint8_t b) { if (verbose) printf("%02x", b); }
void print_short(uint16_t v) { if (verbose) printf("%04x", v); }
void itoa_short(uint16_t v) { if (verbose) printf("%u", v); }
void write_char(char c) { if (verbose) putchar(c); }
void print_phys_port(uint8_t p) { if (verbose) printf("%u", machine.log_to_phys_port[p]); }
void print_sfr_data(void) { }

static int tbl_writes;
static uint32_t lm_act, ipv6_lm_act, protocol_actions;
static uint8_t mld_engine;
static uint32_t router_register;
static struct {
	uint32_t a, key;
	uint16_t ports;
} lut_entries[64];
static uint32_t lut_a, lut_b, lut_c, lut_result;

void reg_read_m(uint16_t reg)
{
	uint32_t value = 0;
	if (reg == RTL837x_TBL_DATA_0)
		value = lut_result;
	if (reg == RTL837X_IGMP_ROUTER_PORT)
		value = router_register;
	for (int i = 3; i >= 0; i--, value >>= 8)
		sfr_data[i] = value;
}
void reg_write_m(uint16_t reg)
{
	if (reg == RTL837X_IGMP_ROUTER_PORT)
		router_register = ((uint32_t)sfr_data[0] << 24) | ((uint32_t)sfr_data[1] << 16) |
				  ((uint32_t)sfr_data[2] << 8) | sfr_data[3];
}

void reg_write(uint16_t reg)
{
	uint32_t word = ((uint32_t)SFR_DATA_24 << 24) | ((uint32_t)SFR_DATA_16 << 16) |
			((uint32_t)SFR_DATA_8 << 8) | SFR_DATA_0;
	if (reg == RTL837X_IPV4_PORT_MC_LM_ACT)
		lm_act = word;
	if (reg == RTL837X_IPV6_PORT_MC_LM_ACT)
		ipv6_lm_act = word;
	if (reg == RTL837X_IGMP_PORT_CFG + (MACHINE_MIN_PORT << 2))
		protocol_actions = word & 0x3ff;
	if (reg == RTL837x_TBL_DATA_0)
		lut_result = word;
	if (reg == RTL837x_TBL_DATA_IN_A)
		lut_a = word;
	if (reg == RTL837x_TBL_DATA_IN_B)
		lut_b = word;
	if (reg == RTL837x_TBL_DATA_IN_C)
		lut_c = word;
	if (reg == RTL837X_TBL_CTRL && SFR_DATA_8 == TBL_L2_UNICAST) {
		tbl_writes++;
		if (lut_result & 0x40000) {
			lut_entries[word >> 16].ports = 0;
			return;
		}
		int index = -1, free_slot = -1;
		for (int i = 0; i < 64; i++) {
			if (lut_entries[i].ports && lut_entries[i].a == lut_a &&
			    lut_entries[i].key == (lut_b & 0x3fffffff)) {
				index = i;
				break;
			}
			if (!lut_entries[i].ports && free_slot < 0)
				free_slot = i;
		}
		if (SFR_DATA_0 & TBL_WRITE) {
			if (index < 0)
				index = free_slot;
			if (index >= 0) {
				lut_entries[index].a = lut_a;
				lut_entries[index].key = lut_b & 0x3fffffff;
				lut_entries[index].ports = (lut_b >> 30) | (lut_c << 2);
			}
		}
		lut_result = index < 0 ? 0x2000 : 0x1000 | index;
	}
}

static uint16_t group_ports(uint16_t vid, const uint8_t *ip)
{
	uint32_t a = 0x5e000000 | ((uint32_t)(ip[1] & 0x7f) << 16) | ((uint16_t)ip[2] << 8) | ip[3];
	uint32_t key = ((uint32_t)(0x2000 | vid) << 16) | 0x0100;
	for (int i = 0; i < 64; i++)
		if (lut_entries[i].ports && lut_entries[i].a == a && lut_entries[i].key == key)
			return lut_entries[i].ports;
	return 0;
}

uint16_t uip_chksum(uint16_t *data, uint16_t len)
{
	uint8_t *bytes = (uint8_t *)data;
	uint32_t sum = 0;
	for (uint16_t i = 0; i < len; i++)
		sum += (uint16_t)bytes[i] << (i & 1 ? 0 : 8);
	while (sum >> 16)
		sum = (sum & 0xffff) + (sum >> 16);
	return HTONS((uint16_t)sum);
}

static int lut = -1;
void reg_bit_set(uint16_t reg, char bit)
{
	if (reg == RTL837X_L2_CTRL && bit == L2_CTRL_LUT_IPMC_HASH) lut = 1;
	if (reg == RTL837X_IGMP_CTRL && bit == IGMP_MLD_ENABLE) mld_engine = 1;
}
void reg_bit_clear(uint16_t reg, char bit)
{
	if (reg == RTL837X_L2_CTRL && bit == L2_CTRL_LUT_IPMC_HASH) lut = 0;
	if (reg == RTL837X_IGMP_CTRL && bit == IGMP_MLD_ENABLE) mld_engine = 0;
}

static uint16_t pvid[16];
uint16_t port_pvid_get(uint8_t port) { return pvid[port]; }

static uint16_t vlan_members(uint16_t vid)
{
	switch (vid) {
	case 1: case 2: case 7: case 20: return 0x3ff;
	case 30: return 0x3ff & ~PORT_BIT(2);
	case 40: return 0x3ff;
	default: return 0;
	}
}
int8_t vlan_get(uint16_t vid)
{
	uint16_t m = vlan_members(vid);
	memset(sfr_data, 0, sizeof(sfr_data));
	if (vid >= 0xfff)
		return -1;
	sfr_data[0] = m && vid != 40 ? 0x02 : 0;
	sfr_data[2] = m >> 8;
	sfr_data[3] = m;
	return 0;
}

bool stp_enabled;
static uint8_t stp_state[16];
uint8_t stp_port_state(uint8_t port) { return stp_state[port]; }

static uint16_t lag_members[4];
static uint16_t link_up = 0x3ff;
uint16_t port_link_mask(void) { return link_up; }
static uint16_t iso_block;
uint16_t port_isolation_get(uint8_t port) { (void)port; return (uint16_t)~iso_block; }
uint16_t port_lag_members_get(uint8_t lag) { return lag_members[lag]; }
uint8_t port_lag_of(uint8_t port)
{
	for (uint8_t lag = 0; lag < 4; lag++)
		if ((lag_members[lag] >> port) & 1)
			return lag;
	return PORT_LAG_NONE;
}

static int fails;
#define CHECK(c, msg) do { if (!(c)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, msg); fails++; } } while (0)

struct wire_in {
	uint8_t dst[6];
	uint8_t src[6];
	struct rtl_tag rtl_tag;
	uint16_t ethertype;
	uint8_t ip[24];
	uint8_t igmp[16];
};

struct wire_out {
	uint8_t dst[6];
	uint8_t src[6];
	struct rtl_tag rtl_tag;
	struct vlan_tag vlan_tag;
	uint16_t ethertype;
	uint8_t ip[24];
	uint8_t igmp[16];
};

static struct wire_in in;
static uint16_t rp;

static void build(uint8_t port, const uint8_t dip[4], uint8_t type, const uint8_t grp[4])
{
	memset(&in, 0, sizeof(in));
	in.dst[0] = 0x01; in.dst[1] = 0x00; in.dst[2] = 0x5e;
	in.dst[3] = dip[1] & 0x7f; in.dst[4] = dip[2]; in.dst[5] = dip[3];
	memcpy(in.src, "\x02\xaa\xbb\xcc\xdd\xee", 6);
	in.rtl_tag.tag = HTONS(RTL_FRAME_TAG_ID);
	in.rtl_tag.version = RTL_FRAME_TAG_VERSION;
	in.rtl_tag.pmask = HTONS(port);
	in.ethertype = HTONS(0x0800);
	in.ip[0] = 0x46;
	in.ip[9] = IGMP_PROTO;
	in.ip[12] = 10; in.ip[15] = 1;
	memcpy(&in.ip[16], dip, 4);
	in.ip[20] = 0x94; in.ip[21] = 0x04;
	in.igmp[0] = type;
	if (type == IGMP_V3_REPORT) {
		in.igmp[7] = 1;
		in.igmp[8] = IGMP_V3_TO_EXCLUDE;
		memcpy(&in.igmp[12], grp, 4);
	} else {
		memcpy(&in.igmp[4], grp, 4);
	}
	memset(uip_buf, 0xa5, sizeof(uip_buf));
	memcpy(uip_buf, &in, sizeof(in));
	uip_len = sizeof(in);
}

static void check_forwarded(uint8_t port, uint16_t vid, const char *what)
{
	struct wire_out *o = (struct wire_out *)&uip_buf[RTL_FRAME_DESC_SIZE];
	char msg[96];

	snprintf(msg, sizeof(msg), "%s: length grows by the VLAN tag", what);
	CHECK(uip_len == sizeof(in) + VLAN_TAG_SIZE, msg);
	snprintf(msg, sizeof(msg), "%s: addresses kept", what);
	CHECK(!memcmp(o->dst, in.dst, 6) && !memcmp(o->src, in.src, 6), msg);
	snprintf(msg, sizeof(msg), "%s: CPU tag for TX", what);
	CHECK(o->rtl_tag.tag == HTONS(RTL_FRAME_TAG_ID) && o->rtl_tag.version == RTL_FRAME_TAG_VERSION
	      && o->rtl_tag.reason == 0 && o->rtl_tag.flags == HTONS(RTL_TAG_LEARN_DIS), msg);
	snprintf(msg, sizeof(msg), "%s: sent to the right ports", what);
	CHECK(o->rtl_tag.pmask == HTONS(((in.igmp[0] == IGMP_QUERY || !rp ? PMASK_9 : rp) & ~PORT_BIT(port))), msg);
	snprintf(msg, sizeof(msg), "%s: tagged with ingress PVID", what);
	CHECK(o->vlan_tag.svlan == HTONS(0x8100) && o->vlan_tag.vlan == HTONS(vid), msg);
	snprintf(msg, sizeof(msg), "%s: IP and IGMP unchanged", what);
	CHECK(o->ethertype == in.ethertype && !memcmp(o->ip, in.ip, sizeof(in.ip))
	      && !memcmp(o->igmp, in.igmp, sizeof(in.igmp)), msg);
}

static struct wire_out tin;

static void build_tagged(uint8_t port, uint16_t tci, const uint8_t dip[4], uint8_t type, const uint8_t grp[4])
{
	build(port, dip, type, grp);
	memset(&tin, 0, sizeof(tin));
	memcpy(tin.dst, in.dst, 6);
	memcpy(tin.src, in.src, 6);
	tin.rtl_tag = in.rtl_tag;
	tin.vlan_tag.svlan = HTONS(0x8100);
	tin.vlan_tag.vlan = HTONS(tci);
	tin.ethertype = in.ethertype;
	memcpy(tin.ip, in.ip, sizeof(tin.ip));
	memcpy(tin.igmp, in.igmp, sizeof(tin.igmp));
	memset(uip_buf, 0xa5, sizeof(uip_buf));
	memcpy(uip_buf, &tin, sizeof(tin));
	uip_len = sizeof(tin);
}

static void check_forwarded_tagged(uint8_t port, const char *what)
{
	struct wire_out *o = (struct wire_out *)&uip_buf[RTL_FRAME_DESC_SIZE];
	char msg[96];

	snprintf(msg, sizeof(msg), "%s: length unchanged", what);
	CHECK(uip_len == sizeof(tin), msg);
	snprintf(msg, sizeof(msg), "%s: addresses kept", what);
	CHECK(!memcmp(o->dst, tin.dst, 6) && !memcmp(o->src, tin.src, 6), msg);
	snprintf(msg, sizeof(msg), "%s: CPU tag for TX", what);
	CHECK(o->rtl_tag.tag == HTONS(RTL_FRAME_TAG_ID) && o->rtl_tag.flags == HTONS(RTL_TAG_LEARN_DIS)
	      && o->rtl_tag.pmask == HTONS(((tin.igmp[0] == IGMP_QUERY || !rp ? PMASK_9 : rp) & ~PORT_BIT(port))), msg);
	snprintf(msg, sizeof(msg), "%s: VLAN tag of the frame kept", what);
	CHECK(o->vlan_tag.svlan == tin.vlan_tag.svlan && o->vlan_tag.vlan == tin.vlan_tag.vlan, msg);
	snprintf(msg, sizeof(msg), "%s: IP and IGMP unchanged", what);
	CHECK(o->ethertype == tin.ethertype && !memcmp(o->ip, tin.ip, sizeof(tin.ip))
	      && !memcmp(o->igmp, tin.igmp, sizeof(tin.igmp)), msg);
}

static const uint8_t all_hosts[4] = {224, 0, 0, 1};
static const uint8_t v3_reports[4] = {224, 0, 0, 22};
static const uint8_t grp[4] = {239, 1, 2, 4};
static const uint8_t grp2[4] = {239, 1, 2, 5};
static const uint8_t alias[4] = {225, 129, 2, 4};
static const uint8_t local_alias[4] = {232, 128, 0, 251};
static const uint8_t none[4] = {0, 0, 0, 0};

static uint8_t *prepare_checksum(void)
{
	uint16_t start = uip_buf[20] == 0x81 ? 26 : 22;
	uint8_t *ip = &uip_buf[start];
	uint16_t ihl = (ip[0] & 0xf) << 2;
	if (uip_len < start + ihl + 8)
		return NULL;
	uint16_t len = uip_len - start;
	ip[2] = len >> 8;
	ip[3] = len;
	uint8_t *body = ip + ihl;
	body[2] = body[3] = 0;
	uint16_t sum = HTONS((uint16_t)~uip_chksum((uint16_t *)body, len - ihl));
	body[2] = sum >> 8;
	body[3] = sum;
	return body;
}

static uint8_t handle(void)
{
	prepare_checksum();
	return igmp_packet_handler();
}

static uint16_t out_ports(void)
{
	struct wire_out *o = (struct wire_out *)&uip_buf[RTL_FRAME_DESC_SIZE];
	return uip_len ? HTONS(o->rtl_tag.pmask) : 0;
}

int main(int argc, char **argv)
{
	if (argc > 1 && !strcmp(argv[1], "-v"))
		verbose = 1;
	for (int i = 0; i < 16; i++)
		pvid[i] = 1;
	pvid[4] = 20;
	igmp_setup();
	igmp_enable();

	build(8, all_hosts, IGMP_QUERY, none);
	CHECK(handle() == 1, "query handled");
	/* The handler computes the real IP and IGMP lengths in this fixture. */
	memcpy(in.ip, uip_buf + RTL_FRAME_DESC_SIZE + offsetof(struct wire_out, ip), sizeof(in.ip));
	memcpy(in.igmp, uip_buf + RTL_FRAME_DESC_SIZE + offsetof(struct wire_out, igmp), sizeof(in.igmp));
	check_forwarded(8, 1, "general query");
	CHECK(lm_act == LOOKUP_MISS_FLOOD && lut == 0, "learning a querier keeps VLAN miss flooding and MAC lookup");

	build(4, v3_reports, IGMP_V3_REPORT, grp);
	CHECK(handle() == 1 && out_ports() == (PMASK_9 & ~PORT_BIT(4)) && !group_ports(20, grp),
	      "a querier in VLAN 1 does not change flooding in VLAN 20");
	build(4, all_hosts, IGMP_QUERY, none);
	CHECK(handle() == 1 && group_ports(20, grp) == PORT_BIT(4), "query in VLAN 20 installs its learned listener");
	build(2, grp, IGMP_V2_REPORT, grp);
	CHECK(handle() == 1 && out_ports() == PORT_BIT(8), "VLAN 1 reports go only towards its querier");
	CHECK(group_ports(1, grp) == (PORT_BIT(2) | PORT_BIT(8)) && group_ports(20, grp) == PORT_BIT(4),
	      "same multicast MAC has separate VID keys and includes the router");
	build(3, grp, IGMP_V1_REPORT, alias);
	handle();
	CHECK(group_ports(1, grp) == (PORT_BIT(2) | PORT_BIT(3) | PORT_BIT(8)),
	      "addresses sharing a MAC retain both listeners");
	build(2, all_hosts, IGMP_V2_LEAVE, grp);
	CHECK(handle() == 1 && out_ports() == PORT_BIT(8) && (group_ports(1, grp) & PORT_BIT(2)),
	      "leave reaches router and a shared port ages normally");
	build(2, all_hosts, IGMP_V2_REPORT, local_alias);
	CHECK(handle() == 1 && !group_ports(1, local_alias), "an address aliasing 224.0.0.x stays flooded");

	build_tagged(8, 0xa002, all_hosts, IGMP_QUERY, none);
	CHECK(handle() == 1, "tagged query handled");
	memcpy(tin.ip, uip_buf + RTL_FRAME_DESC_SIZE + offsetof(struct wire_out, ip), sizeof(tin.ip));
	memcpy(tin.igmp, uip_buf + RTL_FRAME_DESC_SIZE + offsetof(struct wire_out, igmp), sizeof(tin.igmp));
	check_forwarded_tagged(8, "tagged query");
	build_tagged(2, 2, grp, IGMP_V2_REPORT, grp);
	CHECK(handle() == 1 && group_ports(2, grp) == (PORT_BIT(2) | PORT_BIT(8)), "tagged report uses VID 2");
	build_tagged(2, 0xa000, grp, IGMP_V2_REPORT, grp);
	CHECK(handle() == 1 && ((struct wire_out *)&uip_buf[RTL_FRAME_DESC_SIZE])->vlan_tag.vlan == HTONS(0xa001),
	      "priority tag uses PVID and retains priority");
	build_tagged(8, 30, all_hosts, IGMP_QUERY, none);
	CHECK(handle() == 1 && out_ports() == (PMASK_9 & ~(PORT_BIT(2) | PORT_BIT(8))),
	      "query forwarded within its VLAN membership");
	build_tagged(2, 30, grp, IGMP_V2_REPORT, grp);
	CHECK(handle() == 1 && !out_ports() && !group_ports(30, grp), "nonmember cannot report");
	build_tagged(2, 40, grp, IGMP_V2_REPORT, grp);
	CHECK(handle() == 1 && !out_ports() && !group_ports(40, grp), "invalid VLAN cannot report");

	build(2, v3_reports, IGMP_V3_REPORT, grp2);
	uip_buf[offsetof(struct wire_in, igmp) + 3] = 0x01;
	CHECK(igmp_packet_handler() == 1 && !out_ports() && !group_ports(1, grp2), "invalid IP length is dropped");
	build(2, v3_reports, IGMP_V3_REPORT, grp2);
	prepare_checksum()[3] ^= 1;
	CHECK(igmp_packet_handler() == 1 && !out_ports() && !group_ports(1, grp2), "bad checksum does not learn");
	build(2, v3_reports, IGMP_V3_REPORT, grp2);
	uip_buf[offsetof(struct wire_in, igmp) + 10] = 0xff;
	CHECK(handle() == 1 && !group_ports(1, grp2), "truncated source list is skipped");
	build(2, v3_reports, IGMP_V3_REPORT, grp2);
	uip_buf[offsetof(struct wire_in, igmp) + 8] = IGMP_V3_IS_INCLUDE;
	CHECK(handle() == 1 && !group_ports(1, grp2), "empty include does not learn");
	build(2, v3_reports, IGMP_V3_REPORT, grp2);
	uip_buf[offsetof(struct wire_in, igmp) + 8] = IGMP_V3_IS_INCLUDE;
	uip_buf[offsetof(struct wire_in, igmp) + 11] = 1;
	uip_len += 4;
	CHECK(handle() == 1 && (group_ports(1, grp2) & PORT_BIT(2)), "include with a source joins the group");
	build(2, all_hosts, IGMP_QUERY, none);
	uip_buf[offsetof(struct wire_in, ip) + 9] = 17;
	CHECK(handle() == 0 && uip_len == sizeof(in), "non-IGMP left to the caller");
	build(15, all_hosts, IGMP_QUERY, none);
	CHECK(handle() == 1 && !uip_len, "invalid source port dropped");
	build(2, all_hosts, IGMP_QUERY, none);
	uip_len = 14;
	CHECK(handle() == 1 && !uip_len, "truncated source frame dropped");
	build(2, all_hosts, IGMP_QUERY, none);
	uip_len = UIP_CONF_BUFFER_ALLOC_SIZE - RTL_FRAME_DESC_SIZE;
	CHECK(handle() == 1 && !uip_len, "untagged frame too large to extend");
	build_tagged(8, 0x0002, all_hosts, IGMP_QUERY, none);
	uip_len = UIP_CONF_BUFFER_ALLOC_SIZE - RTL_FRAME_DESC_SIZE;
	CHECK(handle() == 1 && uip_len == UIP_CONF_BUFFER_ALLOC_SIZE - RTL_FRAME_DESC_SIZE, "tagged frame that fits forwarded");

	stp_enabled = true;
	memset(stp_state, 3, sizeof(stp_state));
	stp_state[2] = 1;
	build(2, all_hosts, IGMP_QUERY, none);
	CHECK(handle() == 1 && !uip_len, "blocked ingress cannot become a querier");
	iso_block = PORT_BIT(3);
	build(8, all_hosts, IGMP_QUERY, none);
	CHECK(handle() == 1 && out_ports() == (PMASK_9 & ~(PORT_BIT(2) | PORT_BIT(3) | PORT_BIT(8))),
	      "IGMP control obeys ingress isolation and STP egress");
	stp_enabled = false;
	iso_block = 0;
	lag_members[1] = PORT_BIT(5) | PORT_BIT(6);
	build(8, all_hosts, IGMP_QUERY, none);
	CHECK(handle() == 1 && out_ports() == (PMASK_9 & ~(PORT_BIT(6) | PORT_BIT(8))), "one query per LAG");
	lag_members[1] = 0;

	link_up &= ~PORT_BIT(2);
	igmp_tick();
	CHECK(!(group_ports(1, grp) & PORT_BIT(2)), "lost link removes listener without more traffic");
	link_up &= ~PORT_BIT(8);
	igmp_tick();
	CHECK(!group_ports(1, grp) && group_ports(20, grp) == PORT_BIT(4),
	      "losing one querier clears only its VLAN forwarding entries, including table index zero");
	link_up = 0x3ff;
	build(8, all_hosts, IGMP_QUERY, none);
	handle();
	CHECK(group_ports(1, grp) == (PORT_BIT(3) | PORT_BIT(8)), "a query reinstalls live members");
	for (int i = 0; i < 258; i++)
		igmp_tick();
	CHECK(group_ports(20, grp) == 0, "initial router and group age after 260 seconds");
	CHECK(group_ports(1, grp) == 0, "member ages even when the router was refreshed");

	igmp_vlan_changed(1);
	build(2, grp, IGMP_V2_REPORT, grp);
	CHECK(handle() == 1 && !group_ports(1, grp), "VLAN reconfiguration flushes router state");

	CHECK(igmp_static_router_set(30, PORT_BIT(5) | PORT_BIT(2)), "set static router ports");
	build_tagged(4, 30, grp, IGMP_V2_REPORT, grp);
	CHECK(handle() == 1 && out_ports() == PORT_BIT(5), "report reaches only eligible static router");
	CHECK(group_ports(30, grp) == (PORT_BIT(4) | PORT_BIT(5)), "LUT excludes nonmember static router");
	build(2, grp, IGMP_V2_REPORT, grp);
	CHECK(handle() == 1 && !group_ports(1, grp), "static router applies only to its VLAN");
	link_up &= ~PORT_BIT(5);
	igmp_tick();
	CHECK(!group_ports(30, grp), "static port link down withdraws group entry");
	link_up |= PORT_BIT(5);
	igmp_tick();
	CHECK(group_ports(30, grp) == (PORT_BIT(4) | PORT_BIT(5)), "static port link recovery restores entry");
	build_tagged(8, 30, all_hosts, IGMP_QUERY, none);
	CHECK(handle() == 1 && group_ports(30, grp) == (PORT_BIT(4) | PORT_BIT(5) | PORT_BIT(8)),
	      "static and learned routers share the group");
	CHECK(igmp_static_router_set(30, 0) && group_ports(30, grp) == (PORT_BIT(4) | PORT_BIT(8)),
	      "deleting static router keeps the learned router");
	for (uint16_t vid = 100; vid < 116; vid++)
		CHECK(igmp_static_router_set(vid, PORT_BIT(1)), "fill static router table");
	CHECK(!igmp_static_router_set(116, PORT_BIT(1)), "reject overflow without evicting static entries");
	CHECK(igmp_static_router_set(104, 0) && igmp_static_router_set(116, PORT_BIT(1)),
	      "reuse a deleted slot");
	CHECK(!igmp_static_router_set(0, PORT_BIT(1)) && !igmp_static_router_set(4095, PORT_BIT(1)),
	      "reject reserved VLAN IDs");

	igmp_setup();
	CHECK(protocol_actions == (IGMP_FLOOD | MLD_V1_FLOOD | MLD_V2_FLOOD) && lut == 0, "default flood modes");
	mld_router_set(PORT_BIT(8));
	CHECK(!router_register, "static MLD configuration is dormant while snooping is off");
	mld_set(1);
	CHECK(protocol_actions == (IGMP_FLOOD | MLD_V2_FLOOD) && mld_engine && lut == 1 &&
	      lm_act == LOOKUP_MISS_FLOOD && ipv6_lm_act == LOOKUP_MISS_FLOOD, "standalone MLD enables v1 ASIC and IP lookup");
	CHECK(router_register == ((uint32_t)PMASK_9 << 16 | PORT_BIT(8)),
	      "MLD configures static ports and retains dynamic learning");
	igmp_enable();
	CHECK(protocol_actions == (IGMP_TRAP | MLD_V2_FLOOD) && mld_engine && lut == 0,
	      "both enabled retain MLDv1 processing and use VLAN-aware IPv4 lookup");
	mld_set(0);
	CHECK(protocol_actions == (IGMP_TRAP | MLD_V1_FLOOD | MLD_V2_FLOOD) && !mld_engine && lut == 0,
	      "disabling MLD preserves IPv4 snooping");
	CHECK(router_register == (uint32_t)PMASK_9 << 16, "turning off MLD clears only the static hardware bits");
	mld_set(1);
	CHECK((uint16_t)router_register == PORT_BIT(8), "re-enabling restores the configured MLD mask");
	mld_router_set(0);
	CHECK(router_register == (uint32_t)PMASK_9 << 16, "clearing MLD routers preserves learning");
	mld_set(0);
	igmp_setup();
	CHECK(!group_ports(1, grp) && !group_ports(20, grp), "disabling IGMP clears its entries");

	if (fails) {
		printf("test_igmp: %d FAILED\n", fails);
		return 1;
	}
	printf("test_igmp: ALL PASSED\n");
	return 0;
}
