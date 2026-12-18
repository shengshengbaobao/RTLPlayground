#include "stdint.h"
#include "rtl837x_common.h"
#include "rtl837x_sfr.h"
#include "rtl837x_regs.h"
#include "rtl837x_port.h"
#include "rtl837x_phy.h"
#include "rtl837x_serdes.h"
#include "phy.h"
#include "machine.h"
#include "boot.h"

extern __xdata uint8_t sfr_data[4];
extern __code const struct machine machine;
extern __xdata struct machine_runtime machine_detected;

#pragma codeseg BANK5
#pragma constseg BANK5

/*
 * Configure the PHY-Side of the SDS-SDS link between SoC and PHY
 */
static void sds_phy_init(void)
{
	phy_read(0, PHY_MMD30, 0xd);
	uint16_t pval = SFR_DATA_U16;
	if (pval == 0xffff)
		return;

	// PHY Initialization:
	REG_WRITE(0x2f8, 0, 0, pval >> 8, pval);
	// Delay 20mS
	delay(4);

	pval &= 0xfff0;
	pval |= 0x0a;
	REG_WRITE(0x2f4, 0, 0, pval >> 8, pval);
	// Delay 10mS
	delay(2);

	phy_write_mask(0x1, PHY_MMD30, 0xd, pval);

	phy_read(0, PHY_MMD30, 0xd);
	pval = SFR_DATA_U16;
	if (pval == 0xffff)
		return;

	REG_WRITE(0x2f8, 0, 0, pval >> 8, pval);

	pval &= 0xfff0;
	REG_WRITE(0x2f4, 0, 0, pval >> 8, pval);

	phy_write_mask(0x1, PHY_MMD30, 0xd, pval);
}

static bool sds_init(void)
{
	// MAC0 is on the RTL8224 on 8-port copper boards. Check its ID
	// before configuring MMD30, including the N-series PCS swap.
	__bit has_8224 = machine.sds_settings[0].usage == SDS_EPHY &&
		machine.sds_settings[0].sds_settings_t.ephy.type == RTL8224;
	__bit ready = true;
	if (has_8224)
		ready = rtl8224_wait_ready();
	if (has_8224 && ready)
		sds_phy_init();

	if (machine_detected.isN) {
		for (uint8_t sds = 0; sds < 2; sds++) {
			if (machine.sds_flags[sds] & SDS_SKIP_N_POLARITY)
				continue;
			print_string("  N-settings");
			// RX P/N swap for 8B/10B and 64B/66B respectively.
			sds_modify(sds, 0, 0, 0, 0x0200);
			sds_modify(sds, 6, 2, 0, 0x2000);
			if (sds == 0 && has_8224 && ready) {
				// Apply the same 64B/66B polarity to the RTL8224 PCS at reset.
				ready = rtl8224_sds_write(RTL8224_SDS_CMD(0, 6, 2), 0x2000);
			}
		}
	}

	print_string("\nsds_init done\n");
	return ready;
}


static void tm_init(void)
{
	reg_read_m(RTL837X_TM_CTRL2);
	sfr_mask_data(0, TM_CTRL2_EN_LATCH, 0);
	reg_write_m(RTL837X_TM_CTRL2);
}


static void set_phy_power(uint16_t ports, __xdata uint16_t value)
{
#ifdef BOARD_SMI_SOURCE
	// A PHY routed to another bus needs a separate local write mask.
	if (ports & PORT_BIT(BOARD_SMI_SOURCE)) {
		phy_write(BOARD_SMI_SOURCE, PHY_MMD31, 0xa610, value);
		ports &= ~PORT_BIT(BOARD_SMI_SOURCE);
	}
#endif
	if (ports)
		phy_write_mask(ports, PHY_MMD31, 0xa610, value);
}

void rtl837x_init(void) __banked
{
	tm_init();

	print_string("\nrtl837x_init called\n");

	// r65d8:3ffbedff R65d8-3ffbedff

	if (machine.isRTL8373)
		// LED_GLB_ACTIVE
		reg_bit_set(0x65d8, 0x1d);

	machine_detected.failed_phys = 0;
	bool rtl8224_ok = sds_init();
	// Disable all SERDES for configuration
	REG_SET(RTL837X_REG_SDS_MODES, 0x000037ff);

	if (machine_detected.isN) {
		print_string("  TX_POLARITY_SWAP\n");
		// FOR N-Version: #TX_POLARITY_SWAP
		reg_read_m(RTL837X_CFG_PHY_TX_POLARITY_SWAP);
			sfr_data[2] = 0x59;
			sfr_data[3] = 0x6a;
		reg_write_m(RTL837X_CFG_PHY_TX_POLARITY_SWAP);
	}

	for (uint8_t sds = 0; sds < 2; sds++) {
		enum sds_type usage = machine.sds_settings[sds].usage;
		switch (usage) {
			case SDS_EPHY: {
				uint8_t mac = sds ? MAC_SDS1 : MAC_SDS0;
				uint8_t phy_type = machine.sds_settings[sds].sds_settings_t.ephy.type;
				// uint8_t speed = get_phy_max_speed(phy_type);
				switch (phy_type) {
					case RTL8224:
						if (!rtl8224_ok || !phy_config_8224()) {
							rtl8224_ok = false;
							break;
						}
						sds_pcs_config(sds, SDS_10G_QXGMII, true);
						rtl8224_ok = rtl8224_phy_enable();
						if (!rtl8224_ok)
							sds_pcs_config(sds, SDS_OFF, false);
						break;
					case RTL8261BE:
						phy_config_8261(mac);
						sds_pcs_config(sds, SDS_10G_USXGMII, true);
						break;
					case RTL8221B:
#ifdef BOARD_PHY_INIT
						if (!machine_phy_init(mac)) {
							machine_detected.failed_phys |= PORT_BIT(mac);
							print_string("External PHY unavailable\n");
							break;
						}
#endif
						phy_config_8221b(sds);
						// Allways start with SGMII.
						// Link-change will switch over to SDS_2G5_SGMII when 2.5G-link is needed.
						sds_pcs_config(sds, SDS_SGMII, true);
						break;
					default:
						print_string("\tERROR: Unknown phy_type\n");
				}
				break;
			}
			case SDS_FIXED_LINK: {
				enum sds_modes mode = machine.sds_settings[sds].sds_settings_t.fl.mode;
				sds_pcs_config(sds, mode, true);
				break;
			}
			case SDS_SFP:
			default:
				sds_pcs_config(sds, SDS_OFF, false);
				break;
		}
	}

	if (machine.mdi_cfg != MDI_CFG_KEEP_RESET) {
		reg_read_m(RTL837X_CFG_PHY_MDI_REVERSE);
		sfr_mask_data(0, 0x0f, MDI_CFG_VALUE(machine.mdi_cfg));
		reg_write_m(RTL837X_CFG_PHY_MDI_REVERSE);
	}

	if (!rtl8224_ok)
		machine_detected.failed_phys |= 0x0f;

	// Use data MACs for polling and the SMI route for software PHY writes.
	__xdata uint16_t active = MACHINE_PORT_MASK & ~machine_detected.failed_phys;
	__xdata uint16_t phy_mask = active & (machine.isRTL8373 ? 0xff : 0xf0);
	if (machine.sds_settings[0].usage == SDS_EPHY)
		phy_mask |= active & PORT_BIT(MAC_SDS0);
	if (machine.sds_settings[1].usage == SDS_EPHY)
		phy_mask |= active & PORT_BIT(MAC_SDS1);
	REG_SET(RTL837X_REG_SMI_PORT_POLLING, phy_mask);
	set_phy_power(phy_mask, 0x2858);

	// Set bits 0x13 and 0x14 of 0x5fd4
	// r5fd4:0002914a R5fd4-001a914a
	reg_bit_set(0x5fd4, 0x13);
	reg_bit_set(0x5fd4, 0x14);

	// Configure ports MACHINE_MIN_PORT-8:
	//
	// r1538:00000e33 R1538-00000e37 r1538:00000e37 R1538-00000e37 r1538:00000e37 R1538-00000f37
	// [...]
	///
	uint16_t reg = 0x1238; // Port base register for the bits we set
	for (uint8_t i = 0; i <= MACHINE_MAX_PORT; i++) {
		if (machine.log_to_phys_port[i] != NOP)
			// Bit 6 (0x40) enables replacement of the RTL-VLAN tag with an 802.1Q VLAN tag
			REG_SET(reg, 0xf77);
		reg += 0x100;
	}
	REG_SET(0x1238 + (CPU_LOGICAL_PORT << 8), 0xf77);

	// r0b7c:000000d8 R0b7c-000000f8 r6040:00000030 R6040-00000031
	reg_bit_set(0xb7c, 5);

	// R7124-00001050 R7128-00001050 R712c-00001050 R7130-00001050 R7134-00001050 R7138-00001050
	// R713c-00001050 R7140-00001050 R7144-00001050 R7148-00001050

	// Flow control and backpressure for the user ports and CPU MAC.
	reg = 0x7124;
	for (uint8_t i = 0; i <= MACHINE_MAX_PORT; i++) {
		if (machine.log_to_phys_port[i] != NOP)
			REG_SET(reg, 0x1050);
		reg += 4;
	}
	REG_SET(0x7124 + (CPU_LOGICAL_PORT << 2), 0x1050);

	reg_bit_set(RTL837X_REG_HW_CONF, 0);


	// Configure EEE only for copper PHYs that completed startup.
	for (uint8_t port = MACHINE_MIN_PORT; port <= MACHINE_MAX_PORT; port++) {
		if (phy_mask & PORT_BIT(port))
			port_eee_enable(port, EEE_10G | EEE_2G5 | EEE_NORESET);
	}
	set_phy_power(phy_mask, 0x2058);

	// SFP MACs need link polling, even though they have no copper PHY.
	reg_read_m(SMI_GLB_CTRL);
	sfr_mask_data(1, 0xf0, active << 4);
	sfr_mask_data(2, 0x1f, active >> 4);
	reg_write_m(SMI_GLB_CTRL);

	print_string("\nrtl837x_init done\n");
}
