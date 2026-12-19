# Host unit-test harness for RTLPlayground firmware logic.
#
# Compiles selected firmware translation units with host gcc + AddressSanitizer,
# force-including sdcc_shim.h to erase 8051 keywords, and links them against
# mocked hardware edges (support.c). No SDCC, no flashing, no hardware.
#
#   make        build + run all tests
#   make run    run tests
#   make clean

CC       = gcc
SRCROOT  = ..
# -include shim first so __xdata/__code/__banked vanish before any firmware header.
CFLAGS   = -std=gnu11 -g -O1 -Wall -Wextra -Werror -Wno-unused-parameter -Wno-unknown-pragmas \
           -Wno-pointer-sign \
           -DRTLP_HOST_TEST -DDEFAULT_HOSTNAME='"hosttest"' -DMACHINE_PCB_NAME=TEST_BOARD \
           -fsanitize=address,undefined -fno-sanitize-recover=undefined -fno-omit-frame-pointer \
           -include sdcc_shim.h -Istub -I$(SRCROOT) -I$(SRCROOT)/httpd -I$(SRCROOT)/uip
ifeq ($(findstring clang,$(shell $(CC) --version 2>/dev/null)),)
CFLAGS  += -Wno-builtin-declaration-mismatch
endif
LDFLAGS  = -fsanitize=address,undefined

BUILDDIR = build

# One binary per subsystem under test.
TESTS = $(BUILDDIR)/test_cmd_editor \
        $(BUILDDIR)/test_port_tables \
        $(BUILDDIR)/test_page_json \
        $(BUILDDIR)/test_httpd_tx \
        $(BUILDDIR)/test_httpd_telnet \
        $(BUILDDIR)/test_tick_gate \
        $(BUILDDIR)/test_health_idle \
        $(BUILDDIR)/test_timer \
        $(BUILDDIR)/test_cpu_vlan_full \
        $(BUILDDIR)/test_cpu_vlan_restricted \
        $(BUILDDIR)/test_cpu_vlan_8372 \
        $(BUILDDIR)/test_nic_rx \
        $(BUILDDIR)/test_lacp \
        $(BUILDDIR)/test_igmp \
        $(BUILDDIR)/test_acl \
        $(BUILDDIR)/test_dhcp_snoop \
        $(BUILDDIR)/test_ping \
        $(BUILDDIR)/test_wol \
        $(BUILDDIR)/test_rtl8224 \
        $(BUILDDIR)/test_rtl8224_a1 \
        $(BUILDDIR)/test_gpio_exp \
        $(BUILDDIR)/test_serdes_se106 \
        $(BUILDDIR)/test_serdes_dx1006n \
        $(BUILDDIR)/test_uip_split

# The table tests link the register mock and one environment file; stub/
# stands in for the two headers a firmware build generates.
TABLE_ENV = support.c hw_mock.c env_tables.c $(SRCROOT)/cmd_editor.c \
            $(SRCROOT)/rtl837x_port.c $(SRCROOT)/httpd/page_impl.c \
            $(SRCROOT)/httpd/html_out.c $(SRCROOT)/httpd/page_maintenance.c $(SRCROOT)/machine.c

all: run stp

stp:
	$(MAKE) -C stp

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

# cmd_editor.c is compiled UNMODIFIED from the firmware tree.
$(BUILDDIR)/test_cmd_editor: test_cmd_editor.c support.c $(SRCROOT)/cmd_editor.c | $(BUILDDIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

# rtl837x_port.c and httpd/page_impl.c are compiled UNMODIFIED from the firmware tree.
$(BUILDDIR)/test_port_tables: test_port_tables.c $(TABLE_ENV) hw_mock.h | $(BUILDDIR)
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@ $(LDFLAGS)

# rtl837x_acl.c and rtl837x_acl_cmd.c are compiled UNMODIFIED from the firmware tree.
$(BUILDDIR)/test_acl: test_acl.c support.c hw_mock.c env_tables.c $(SRCROOT)/cmd_editor.c $(SRCROOT)/rtl837x_acl.c $(SRCROOT)/rtl837x_acl_cmd.c $(SRCROOT)/rtl837x_storm.c $(SRCROOT)/machine.c hw_mock.h | $(BUILDDIR)
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@ $(LDFLAGS)

$(BUILDDIR)/test_dhcp_snoop: CFLAGS += -DRTLP_TEST_REAL_DHCP_SNOOP
$(BUILDDIR)/test_dhcp_snoop: test_dhcp_snoop.c support.c hw_mock.c env_tables.c $(SRCROOT)/cmd_editor.c $(SRCROOT)/rtl837x_acl.c $(SRCROOT)/rtl837x_dhcp_snoop.c hw_mock.h | $(BUILDDIR)
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@ $(LDFLAGS)

$(BUILDDIR)/test_tick_gate: test_tick_gate.c support.c $(SRCROOT)/cmd_editor.c $(SRCROOT)/timer.c | $(BUILDDIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

$(BUILDDIR)/test_health_idle: test_health_idle.c support.c $(SRCROOT)/cmd_editor.c $(SRCROOT)/health_idle.h | $(BUILDDIR)
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@ $(LDFLAGS)

# timer.c is compiled UNMODIFIED from the firmware tree.
$(BUILDDIR)/test_timer: test_timer.c support.c $(SRCROOT)/cmd_editor.c $(SRCROOT)/timer.c | $(BUILDDIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

# Exercise the production RX ring reader; only the hardware DMA edge is mocked.
# Discard unused TX functions so this RX fixture needs no TX register mocks.
$(BUILDDIR)/test_nic_rx: test_nic_rx.c $(SRCROOT)/rtl837x_nic.c $(SRCROOT)/rtl837x_nic.h | $(BUILDDIR)
	$(CC) $(CFLAGS) -ffunction-sections -fdata-sections $(filter %.c,$^) -o $@ $(LDFLAGS) -Wl,--gc-sections

$(BUILDDIR)/test_page_json: test_page_json.c $(TABLE_ENV) hw_mock.h | $(BUILDDIR)
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@ $(LDFLAGS)

# rtl837x_lacp.c is compiled UNMODIFIED from the firmware tree.
$(BUILDDIR)/test_lacp: test_lacp.c $(SRCROOT)/rtl837x_lacp.c $(SRCROOT)/timer.c | $(BUILDDIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

$(BUILDDIR)/test_igmp: test_igmp.c $(SRCROOT)/rtl837x_igmp.c | $(BUILDDIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

# rtl837x_pins.c is compiled UNMODIFIED from the firmware tree.
$(BUILDDIR)/test_gpio_exp: test_gpio_exp.c hw_mock.c $(SRCROOT)/rtl837x_pins.c hw_mock.h | $(BUILDDIR)
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@ $(LDFLAGS)

$(BUILDDIR)/test_rtl8224: CFLAGS += -I$(SRCROOT)/machine -DFRIENDLY_NAME='"UGREEN CM754-15812 A2"'
$(BUILDDIR)/test_rtl8224: test_rtl8224.c hw_mock.c $(SRCROOT)/rtl837x_init.c $(SRCROOT)/rtl837x_phy.c $(SRCROOT)/rtl837x_pins.c $(SRCROOT)/timer.c $(SRCROOT)/machine/pcb/CM754_15812_A2.c $(SRCROOT)/rtl837x_phy.h $(SRCROOT)/machine.h hw_mock.h | $(BUILDDIR)
	$(CC) $(CFLAGS) -ffunction-sections -fdata-sections $(filter %.c,$^) -o $@ $(LDFLAGS) -Wl,--gc-sections

$(BUILDDIR)/test_rtl8224_a1: CFLAGS += -I$(SRCROOT)/machine -DRTLP_CM754_A1 -DFRIENDLY_NAME='"UGREEN CM754-35049 A1"'
$(BUILDDIR)/test_rtl8224_a1: test_rtl8224.c hw_mock.c $(SRCROOT)/rtl837x_init.c $(SRCROOT)/rtl837x_phy.c $(SRCROOT)/rtl837x_pins.c $(SRCROOT)/timer.c $(SRCROOT)/machine/pcb/CM754_35049_A1.c $(SRCROOT)/rtl837x_phy.h $(SRCROOT)/machine.h hw_mock.h | $(BUILDDIR)
	$(CC) $(CFLAGS) -ffunction-sections -fdata-sections $(filter %.c,$^) -o $@ $(LDFLAGS) -Wl,--gc-sections

# Exercise the same SerDes code and board definitions linked into firmware.
$(BUILDDIR)/test_serdes_se106: CFLAGS += -DRTLP_TEST_SE106=1 -DFRIENDLY_NAME='"Mercury SE106"'
$(BUILDDIR)/test_serdes_se106: $(SRCROOT)/machine/pcb/2088500474.c
$(BUILDDIR)/test_serdes_dx1006n: CFLAGS += -DRTLP_TEST_SE106=0 -DFRIENDLY_NAME='"DOTX DX-1006N"'
$(BUILDDIR)/test_serdes_dx1006n: $(SRCROOT)/machine/pcb/DX_1006N.c
$(BUILDDIR)/test_serdes_se106 $(BUILDDIR)/test_serdes_dx1006n: CFLAGS += -I$(SRCROOT)/machine
$(BUILDDIR)/test_serdes_se106 $(BUILDDIR)/test_serdes_dx1006n: test_serdes.c hw_mock.c $(SRCROOT)/rtl837x_phy.c $(SRCROOT)/rtl837x_serdes.c $(SRCROOT)/sfp.c $(SRCROOT)/timer.c $(SRCROOT)/machine.h $(SRCROOT)/machine/machine_defs.h $(SRCROOT)/rtl837x_serdes.h $(SRCROOT)/sfp.h hw_mock.h | $(BUILDDIR)
	$(CC) $(CFLAGS) -ffunction-sections -fdata-sections $(filter %.c,$^) -o $@ $(LDFLAGS) -Wl,--gc-sections

$(BUILDDIR)/test_uip_split: test_uip_split.c $(SRCROOT)/uip/uip-split.c | $(BUILDDIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

# httpd/httpd.c and uip/uip.c are compiled UNMODIFIED from the firmware tree;
# this test carries the environment below them itself.
HTTPD_TEST_SRCS = test_httpd_tx.c $(SRCROOT)/httpd/httpd.c $(SRCROOT)/httpd/html_out.c $(SRCROOT)/httpd/sessions.c \
                 $(SRCROOT)/uip/uip.c $(SRCROOT)/uip/uip_arp.c $(SRCROOT)/timer.c $(SRCROOT)/dhcp.c

$(BUILDDIR)/test_httpd_tx $(BUILDDIR)/test_httpd_telnet: CFLAGS += -ffunction-sections -fdata-sections
$(BUILDDIR)/test_httpd_tx $(BUILDDIR)/test_httpd_telnet: LDFLAGS += -Wl,--gc-sections
$(BUILDDIR)/test_httpd_telnet: CFLAGS += -DTELNET_CONSOLE
$(BUILDDIR)/test_httpd_telnet: $(SRCROOT)/telnetd.c $(SRCROOT)/telnetd.h
$(BUILDDIR)/test_httpd_tx $(BUILDDIR)/test_httpd_telnet: $(HTTPD_TEST_SRCS) | $(BUILDDIR)
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@ $(LDFLAGS)

# CPU VLAN initialization with full and reduced user-port ranges.
$(BUILDDIR)/test_cpu_vlan_restricted: CFLAGS += -DMACHINE_MAX_PORT=7
$(BUILDDIR)/test_cpu_vlan_8372: CFLAGS += -DMACHINE_MAX_PORT=7 -DMACHINE_MIN_PORT=3 -DRTLP_TEST_IS8373=0
$(BUILDDIR)/test_cpu_vlan_full $(BUILDDIR)/test_cpu_vlan_restricted $(BUILDDIR)/test_cpu_vlan_8372: test_cpu_vlan.c $(TABLE_ENV) | $(BUILDDIR)
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@ $(LDFLAGS)

$(BUILDDIR)/test_ping: test_ping.c $(SRCROOT)/ping.c $(SRCROOT)/ping.h $(SRCROOT)/timer.c | $(BUILDDIR)
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@ $(LDFLAGS)

$(BUILDDIR)/test_wol: test_wol.c $(SRCROOT)/wol.c $(SRCROOT)/wol.h | $(BUILDDIR)
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@ $(LDFLAGS)

run: $(TESTS)
	@fail=0; for t in $(TESTS); do \
		echo "=== $$t ==="; \
		$$t || fail=1; \
		echo; \
	done; \
	if [ $$fail -ne 0 ]; then echo "TESTS FAILED"; exit 1; else echo "ALL TESTS PASSED"; fi

clean:
	rm -rf $(BUILDDIR)
	$(MAKE) -C stp clean

.PHONY: all run stp clean
