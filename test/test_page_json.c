/*
 * test_page_json.c - the JSON generators of httpd/page_impl.c, fed by the
 * table code of rtl837x_port.c over the simulated engine. Both modules are
 * compiled unmodified, so what the web page shows is checked against what
 * the CLI configured, through the same bytes the switch would hold.
 */
#include "stdint.h"
#include "stdio.h"
#include "string.h"
#include "stdlib.h"

#include "rtl837x_common.h"
#include "rtl837x_regs.h"
#include "rtl837x_port.h"
#include "rtl837x_dhcp_snoop.h"
#include "rtl837x_cabletest.h"
#include "machine.h"
#include "phy.h"
#include "page_impl.h"
#include "ntp.h"
#include "test/support.h"
#include "test/hw_mock.h"

extern uint8_t  outbuf[TCP_OUTBUF_SIZE];
extern uint16_t slen;
extern uint8_t  vlan_names[VLAN_NAMES_SIZE];
extern uint16_t vlan_ptr;
extern uint16_t management_vlan;
extern uint32_t test_ntp_local_time;
extern int16_t test_ntp_offset;

/* The response body: what follows the blank line after the header. */
static const char *body(void)
{
	outbuf[slen < TCP_OUTBUF_SIZE ? slen : TCP_OUTBUF_SIZE - 1] = 0;
	const char *p = strstr((const char *)outbuf, "\r\n\r\n");
	return p ? p + 4 : (const char *)outbuf;
}

static int has(const char *needle) { return strstr(body(), needle) != 0; }

static int count(const char *needle)
{
	int n = 0;
	for (const char *p = body(); (p = strstr(p, needle)); p += strlen(needle))
		n++;
	return n;
}

/* Brackets and braces balance outside strings, quotes pair up. */
static int balanced(void)
{
	int depth = 0, instr = 0;
	for (const char *p = body(); *p; p++) {
		if (*p == '"') { instr = !instr; continue; }
		if (instr) continue;
		if (*p == '{' || *p == '[') depth++;
		if (*p == '}' || *p == ']') depth--;
		if (depth < 0) return 0;
	}
	return depth == 0 && !instr;
}

static void name_vlan(uint16_t vid, const char *name)
{
	static const char h[] = "0123456789abcdef";
	vlan_names[vlan_ptr++] = h[(vid >> 8) & 0xf];
	vlan_names[vlan_ptr++] = h[(vid >> 4) & 0xf];
	vlan_names[vlan_ptr++] = h[vid & 0xf];
	while (*name) vlan_names[vlan_ptr++] = *name++;
	vlan_names[vlan_ptr++] = ' ';
	vlan_names[vlan_ptr] = 0;
}

static void make_vlan(uint16_t vid, uint16_t members, uint16_t tagged)
{
	vlan_settings.vlan = vid;
	vlan_settings.members = members;
	vlan_settings.tagged = tagged;
	vlan_create();
}

static void t_vlan(void)
{
	printf("[test] /vlan.json shows what vlan_create and pvid wrote\n");
	hw_reset(); out_reset(); vlan_ptr = 0; vlan_names[0] = 0;
	make_vlan(10, 0x0015, 0x0004);
	name_vlan(10, "lab");
	port_pvid_set(0, 10);
	port_pvid_set(2, 10);
	port_pvid_set(4, 20);
	send_vlan(10);
	char want[32];
	snprintf(want, sizeof want, "\"untagged_members\":[");
	CHECK(has(want), "untagged_members is the entry word");
	CHECK(has("\"name\":\"lab\""), "name comes from the name table");
	CHECK(has("\"pvid\":[1,3]"), "pvid array has ports 1 and 3, not 5");
	CHECK(balanced(), "valid JSON");
}

static void t_vlanlist(void)
{
	printf("[test] /vlanlist.json lists the VLANs that exist\n");
	hw_reset(); out_reset(); vlan_ptr = 0; vlan_names[0] = 0;
	make_vlan(10, 0x0015, 0x0004);
	make_vlan(20, 0x00f0, 0x0000);
	make_vlan(4094, 0x0001, 0x0000);
	name_vlan(10, "lab");
	name_vlan(4094, "top");
	management_vlan = 10;
	send_vlanlist(1);
	CHECK(has("\"mgmt\":10"), "management VLAN");
	CHECK(has("{\"id\":10,\"name\":\"lab\"}"), "VLAN 10 with its name");
	CHECK(has("{\"id\":20,\"name\":\"\"}"), "VLAN 20 without a name");
	CHECK(has("{\"id\":4094,\"name\":\"top\"}"), "VLAN 4094 is the last one listed");
	CHECK(count("\"id\":") == 3, "and nothing else");
	CHECK(balanced(), "valid JSON");
	vlan_delete(20);
	send_vlanlist(1);
	CHECK(count("\"id\":") == 2 && !has("\"id\":20"), "a deleted VLAN drops out");
	/* A full response continues at the first valid VID that did not fit. */
	hw_reset(); vlan_names[0] = 0;
	for (uint16_t vid = 1; vid <= 4094; vid++)
		make_vlan(vid, 1, 0);
	uint16_t start = 1;
	while (start <= 4094) {
		send_vlanlist(start);
		CHECK(slen < TCP_OUTBUF_SIZE && balanced(), "complete VLAN page");
		int n = count("\"id\":");
		CHECK(n > 0, "nonempty VLAN page");
		if (!n) break;
		const char *next = strstr(body(), "\"next\":");
		start += n;
		CHECK(start == 4095 ? !next : next && atoi(next + 7) == start, "next VLAN cursor");
	}
	CHECK(start == 4095, "all 4094 VLANs covered");
	management_vlan = 1;
}

static const uint8_t base_mac[6] = { 0x00, 0x11, 0x22, 0x33, 0x44, 0x00 };

static void put(uint16_t idx, uint8_t last, uint16_t vid, uint8_t logicalport, bool st)
{
	uint8_t m[6];
	memcpy(m, base_mac, 6);
	m[5] = last;
	hw_l2_put(idx, m, vid, logicalport, st);
}

static void t_l2(void)
{
	printf("[test] /l2.json walks the table\n");
	hw_reset(); out_reset();
	put(0x010, 0x01, 1, 4, false);
	put(0x020, 0x02, 2, CPU_LOGICAL_PORT, true);
	put(0x8f0, 0x03, 1, 7, false);
	send_l2(0);
	CHECK(count("\"mac\":") == 4, "three entries, and the first one again: that repeat is how the page sees the wrap");
	CHECK(count("\"idx\":\"0010\"") == 2 && strstr(body(), "\"idx\":\"0010\"}]"), "the repeat closes the list");
	CHECK(has("{\"vlan\":\"001\",\"mac\":\"00:11:22:33:44:01\",\"type\":\"l\",\"port\":5,\"lag\":0,\"idx\":\"0010\"}"), "learned entry, VLAN, port and index");
	CHECK(has("\"mac\":\"00:11:22:33:44:02\",\"type\":\"s\",\"port\":0"), "static entry on the CPU port");
	CHECK(has("\"idx\":\"08f0\""), "an index above 0x800 keeps its high bit");
	CHECK(balanced(), "valid JSON");

	out_reset();
	send_l2(0x100);
	const char *b = body();
	CHECK(strstr(b, "44:03") && strstr(b, "44:03") < strstr(b, "44:01"), "starting at 0x100 lists 0x8f0 first and wraps");
	CHECK(count("\"mac\":") == 4 && count("44:03") == 2, "and still finds all three before repeating 0x8f0");
}

static void t_l2_delete_protection(void)
{
	printf("[test] /l2_del.json protects static entries and stale indices\n");
	hw_reset();
	put(0x010, 1, 1, CPU_LOGICAL_PORT, true);
	put(0x020, 2, 1, 4, true);
	put(0x030, 3, 1, 4, false);
	put(0x040, 4, 1, CPU_LOGICAL_PORT, false);
	out_reset();
	l2_delete(0x010);
	CHECK(has("\"result\":0") && hw_l2_count() == 4, "static CPU entry is protected");
	out_reset();
	l2_delete(0x020);
	CHECK(has("\"result\":0") && hw_l2_count() == 4, "static user entry is protected");
	out_reset();
	l2_delete(0x025);
	CHECK(has("\"result\":0") && hw_l2_count() == 4, "stale index cannot delete the next entry");
	out_reset();
	l2_delete(0x040);
	CHECK(has("\"result\":0") && hw_l2_count() == 4, "learned CPU entry is protected");
}

/* Walk the table the way the page does: ask for the index after the last
 * entry of each page until an index comes back that was seen before. */
static void t_l2_page(void)
{
	printf("[test] /l2.json pages the way the web page walks it\n");
	hw_reset(); out_reset();
	for (int i = 0; i < 40; i++)
		put(0x100 + i * 3, 0x10 + i, 1, i % 8, false);
	uint8_t seen[4096 / 8] = { 0 };
	int pages = 0, unique = 0, wrapped = 0, idx = 0, biggest = 0;
	while (!wrapped && pages < 10) {
		out_reset();
		send_l2(idx);
		pages++;
		if (slen > TCP_OUTBUF_SIZE || !balanced())
			break;
		if ((int)slen > biggest)
			biggest = slen;
		int n = 0, last = -1;
		for (const char *p = body(); (p = strstr(p, "\"idx\":\"")); p += 7) {
			int v = (int)strtol(p + 7, 0, 16);
			n++;
			if (seen[v >> 3] & (1 << (v & 7))) { wrapped = 1; break; }
			seen[v >> 3] |= 1 << (v & 7);
			unique++;
			last = v;
		}
		if (!n)
			break;
		idx = last + 1;
	}
	CHECK(wrapped, "the walk ends on a repeated index");
	CHECK(unique == 40, "and has visited every entry once");
	CHECK(pages == 2, "in two pages");
	CHECK(biggest <= TCP_OUTBUF_SIZE, "no page outgrows outbuf");
	CHECK(balanced(), "every page is valid JSON");
}

static void t_dhcp_bindings(void)
{
	printf("[test] /dhcp_bindings.json exports confirmed IPv4 leases by VLAN and MAC\n");
	memset(dhcp_bind, 0, sizeof(dhcp_bind));
	out_reset();
	send_dhcp_bindings();
	CHECK(!strcmp(body(), "[]"), "empty binding table");

	dhcp_bind[0] = (struct dhcp_binding){
		.mac = {0x02, 0xaa, 0xbb, 0xcc, 0xdd, 0xee},
		.ip = {192, 168, 1, 101}, .vid = 1, .state = DHCP_BIND_BOUND,
		.hostname = "test-client.local",
	};
	dhcp_bind[1] = dhcp_bind[0];
	dhcp_bind[1].vid = 257;
	dhcp_bind[1].ip[2] = 2;
	dhcp_bind[1].hostname[0] = 0;
	dhcp_bind[2] = dhcp_bind[0];
	dhcp_bind[2].state = DHCP_BIND_PENDING;
	out_reset();
	send_dhcp_bindings();
	CHECK(count("\"mac\":") == 2, "pending binding omitted");
	CHECK(has("{\"vlan\":1,\"mac\":\"02:aa:bb:cc:dd:ee\",\"ip\":\"192.168.1.101\",\"hostname\":\"test-client.local\"}"),
	      "VLAN 1 gets its own IP and hostname");
	CHECK(has("{\"vlan\":257,\"mac\":\"02:aa:bb:cc:dd:ee\",\"ip\":\"192.168.2.101\"}"),
	      "the same MAC in a different VLAN keeps a distinct IP");

	for (uint8_t i = 0; i < DHCP_BIND_MAX; i++) {
		dhcp_bind[i] = dhcp_bind[0];
		dhcp_bind[i].vid = 4094;
		dhcp_bind[i].mac[5] = i;
		memset(dhcp_bind[i].ip, 254, sizeof(dhcp_bind[i].ip));
		memset(dhcp_bind[i].hostname, 'a', DHCP_HOSTNAME_MAX);
		dhcp_bind[i].hostname[DHCP_HOSTNAME_MAX] = 0;
	}
	out_reset();
	send_dhcp_bindings();
	CHECK(count("\"hostname\":") == DHCP_BIND_MAX && slen < TCP_OUTBUF_SIZE && balanced(),
	      "the full binding table fits in one valid JSON response");
}

static void t_dhcp_snoop_status(void)
{
	printf("[test] /information.json reports the live DHCP snooping configuration\n");
	hw_reset(); out_reset();
	dhcp_snoop_on = 1;
	dhcp_snoop_trust = (1 << 0) | (1 << 3);
	send_basic_info();
	CHECK(has("\"hw_ver\":\"HOSTTEST\"") && has("\"pcb_ver\":\"TEST_BOARD\"") &&
	      has("\"hostname\":\"hosttest\""), "product, PCB and hostname are distinct");
	CHECK(has("\"dhcp_snoop\":true,\"dhcp_trusted_ports\":[1,4]"), "trusted logical ports become front-panel numbers");
	CHECK(balanced(), "valid JSON");

	out_reset();
	dhcp_snoop_on = 0;
	dhcp_snoop_trust = 0;
	send_basic_info();
	CHECK(has("\"dhcp_snoop\":false,\"dhcp_trusted_ports\":[]"), "snooping off with no trusted ports");
}

static void t_current_time(void)
{
	printf("[test] /information.json reports the device local clock when set\n");
	hw_reset(); out_reset();
	send_basic_info();
	CHECK(has("\"current_time\":null") && balanced(), "unsynchronised clock is null");

	out_reset();
	ntp_state.synced = 1;
	ntp_state.enabled = 1;
	ntp_state.offset = -300;
	ntp_state.at = 0x1234;
	ntp_state.stratum = 2;
	ntp_state.addr[0] = 192;
	ntp_state.addr[1] = 168;
	ntp_state.addr[3] = 1;
	test_ntp_local_time = 0x80123456;
	test_ntp_offset = -240;
	send_basic_info();
	CHECK(has("\"current_time\":\"0x80123456\"") && balanced(), "local time keeps all four bytes");
	CHECK(has("\"time_offset\":-240,\"time_dst\":true"), "effective offset includes daylight saving");
	CHECK(has("\"ntp_enabled\":true,\"ntp_address\":\"192.168.0.1\""), "NTP is enabled and has a server address");
	CHECK(has("\"time_last_sync\":\"0x00001234\",\"time_stratum\":2"), "uptime and source of the last synchronisation");
	memset(&ntp_state, 0, sizeof(ntp_state));
}

extern uint8_t flash_image[CONFIG_LEN];
extern uint32_t flash_bytes_read;

static void t_config(void)
{
	char cfg[301];

	printf("[test] /config reads the flash a chunk at a time\n");
	for (int i = 0; i < 300; i++)
		cfg[i] = (i % 20 == 19) ? '\n' : 'a' + i % 20;
	cfg[300] = 0;
	memset(flash_image, 0, sizeof(flash_image));
	memcpy(flash_image, cfg, 300);
	hw_reset(); out_reset();
	flash_bytes_read = 0;
	send_config();
	printf("      %u bytes read from the flash\n", (unsigned)flash_bytes_read);
	CHECK(!strcmp(body(), cfg), "the configuration is sent up to its NUL");
	CHECK(flash_bytes_read <= 2 * 256 + 300, "two chunks are scanned for the NUL, then the text is read");
}

static void t_status_macs(void)
{
	const char *p1, *end, *mac;

	printf("[test] /traffic.json reports the MAC addresses learned on each port\n");
	hw_reset(); out_reset();
	hw_reg_set(RTL837X_L2_LRN_PORT_CONSTRT_CNT + (1 << 2), 0x21);
	send_traffic(true);
	p1 = strstr(body(), "\"port\":2,");
	end = p1 ? strchr(p1, '}') : NULL;
	mac = p1 ? strstr(p1, "\"macs\":\"0x21\"") : NULL;
	CHECK(mac && mac < end, "port 1 shows its learned count");
	CHECK(has("\"macs\":\"0x0\""), "a port without learned addresses shows 0");
	CHECK(slen <= TCP_OUTBUF_SIZE, "fits the buffer");
	CHECK(balanced(), "valid JSON");
}

static void t_traffic_link(void)
{
	extern uint16_t test_phy_status[10];
	printf("[test] /traffic.json reports resolved duplex on live links\n");
	hw_reset(); out_reset();
	hw_reg_set(RTL837X_REG_LINKS_STS, 0x000f0000);
	hw_reg_set(RTL837X_REG_LINKS, 0x0000f511);
	test_phy_status[0] = 0x0010; // 100M half duplex
	test_phy_status[1] = 0x0010 | PHYSR_FULL_DUPLEX;
	test_phy_status[2] = 0xffff; // unresolved PHY status with MAC reporting 2.5G
	send_traffic(true);
	CHECK(has("\"port\":1,\"link\":\"100M\",\"full_duplex\":false"), "100M half duplex comes from the PHY");
	CHECK(has("\"port\":2,\"link\":\"100M\",\"full_duplex\":true"), "100M full duplex comes from the PHY");
	CHECK(has("\"port\":3,\"link\":\"2.5G\",\"txG\":"), "omit duplex while the PHY status is unresolved");
	CHECK(has("\"port\":4,\"link\":\"DOWN\",\"txG\":"), "unsupported speed has no duplex value");
	CHECK(has("\"port\":5,\"link\":\"DOWN\",\"txG\":"), "down port has no duplex value");
	CHECK(balanced(), "valid JSON");
	memset(test_phy_status, 0, sizeof(test_phy_status));
}

static void t_status_counters(void)
{
	printf("[test] /traffic.json prints 64-bit packet counters in full\n");
	hw_reset(); out_reset();
	hw_counter_set(0, STAT_COUNTER_TX_PKTS, 0x100000005ULL);
	hw_counter_set(0, STAT_COUNTER_RX_PKTS, 0x00000000000000ffULL);
	hw_counter_set(1, STAT_COUNTER_TX_PKTS, 0x00000001ffffffffULL);
	send_traffic(true);
	CHECK(has("\"txG\":\"0x100000005\""), "a counter past 2^32 keeps the zeros of its low word");
	CHECK(has("\"rxG\":\"0xff\""), "a small counter stays short");
	CHECK(has("\"txG\":\"0x1ffffffff\""), "a low word of all ones");
	CHECK(has("\"txB\"") && has("\"rxB\""), "full traffic includes error counters");
	unsigned long full_writes = hw_writes;
	hw_reset(); out_reset();
	send_traffic(false);
	CHECK(!has("\"txB\"") && !has("\"rxB\"") && balanced(), "summary omits error counters");
	CHECK(full_writes - hw_writes == MACHINE_MAX_PORT - MACHINE_MIN_PORT + 1,
	      "summary skips one shared error counter read per port");
	hw_counter_set(0, STAT_COUNTER_TX_PKTS, 0x100000005ULL);
	out_reset();
	send_counters(1);
	CHECK(has("\"0x100000005\"") && has("\"0x0\""), "/counters.json prints them the same way");
	CHECK(slen <= TCP_OUTBUF_SIZE, "fits the buffer");
	CHECK(balanced(), "valid JSON");
}

static void t_cabletest(void)
{
	printf("[test] /cabletest.json reports progress and results\n");
	out_reset();
	ct_port = 4;
	ct_state = 1;
	send_cabletest();
	CHECK(has("\"state\":\"running\"") && has("\"pairs\":[]"), "pending test has no results");
	out_reset();
	ct_state = 0;
	ct_have = ct_valid = 1;
	ct_result[0] = CABLE_RESULT_OK;
	ct_result[1] = CABLE_RESULT_OPEN;
	ct_len[1] = 123;
	send_cabletest();
	CHECK(has("\"state\":\"done\"") &&
	      has("{\"status\":1,\"distance_dm\":null}") &&
	      has("{\"status\":2,\"distance_dm\":123}") &&
	      count("\"distance_dm\"") == 4 && balanced(), "four pairs report distance only for faults");
	out_reset();
	ct_valid = 0;
	send_cabletest();
	CHECK(has("\"state\":\"timeout\"") && has("\"pairs\":[]"), "timeout has no results");
}

int main(void)
{
	printf("== httpd/page_impl.c JSON tests ==\n");
	t_vlan();
	t_vlanlist();
	t_l2();
	t_l2_delete_protection();
	t_l2_page();
	t_dhcp_bindings();
	t_dhcp_snoop_status();
	t_current_time();
	t_status_counters();
	t_status_macs();
	t_traffic_link();
	t_config();
	t_cabletest();
	printf("\n%d checks, %d failed\n", tests_run, tests_failed);
	return tests_failed ? 1 : 0;
}
