#include "stdint.h"
#include "rtl837x_common.h"
#include "rtl837x_sfr.h"
#include "rtl837x_regs.h"
#include "rtl837x_port.h"
#include "rtl837x_serdes.h"
#include "machine.h"
#include "sfp.h"

extern __xdata uint8_t sfr_data[4];
extern __code const struct machine machine;
extern __xdata struct machine_runtime machine_detected;

#pragma codeseg BANK2
#pragma constseg BANK2

struct sds_patch_entry {
    uint8_t page;
    uint8_t reg;
    uint16_t value;
};

#define LAST {0xff, 0xff, 0xffff}

static __code const struct sds_patch_entry patch_an_10p3125g_a[] = {
	{0x21, 0x10, 0x4480},
	{0x21, 0x13, 0x0400},
	{0x21, 0x18, 0x6D02},
	{0x21, 0x1B, 0x424E},
	{0x21, 0x1D, 0x0002},
	{0x36, 0x1C, 0x1390},
	{0x2E, 0x04, 0x0080},
	{0x2E, 0x06, 0x0408},
	{0x2E, 0x07, 0x020D},
	{0x2E, 0x09, 0x0601},
	{0x2E, 0x0B, 0x222C},
	{0x2E, 0x0C, 0x9217},
	{0x2E, 0x16, 0x0743},
	{0x2E, 0x1D, 0xABB0},
	LAST
};

static __code const struct sds_patch_entry patch_an_10p3125g_b[] = {
	{0x21, 0x10, 0x4480},
	{0x21, 0x13, 0x0400},
	{0x21, 0x18, 0x6D02},
	{0x21, 0x1B, 0x424E},
	{0x21, 0x1D, 0x0002},
	{0x36, 0x1C, 0x1390},
	{0x36, 0x14, 0x003F},
	{0x36, 0x10, 0x0200},
	{0x2E, 0x04, 0x0080},
	{0x2E, 0x06, 0x0408},
	{0x2E, 0x07, 0x020D},
	{0x2E, 0x09, 0x0601},
	{0x2E, 0x0B, 0x222C},
	{0x2E, 0x0C, 0xA217},
	{0x2E, 0x0D, 0xFE40},
	{0x2E, 0x15, 0xF5C1},
	{0x2E, 0x16, 0x0443},
	{0x2E, 0x1D, 0xABB0},
	LAST
};

static __code const struct sds_patch_entry patch_an_3p125g_a[] = {
	{0x21, 0x10, 0x6480},
	{0x21, 0x13, 0x0400},
	{0x21, 0x18, 0x6D02},
	{0x21, 0x1B, 0x424E},
	{0x21, 0x1D, 0x0002},
	{0x36, 0x1C, 0x1390},
	{0x28, 0x04, 0x0080},
	{0x28, 0x09, 0x0601},
	{0x28, 0x0B, 0x232C},
	{0x28, 0x0C, 0x9217},
	{0x28, 0x0F, 0x5B50},
	{0x28, 0x16, 0x0443},
	{0x28, 0x1D, 0xABB0},
	LAST
};

static __code const struct sds_patch_entry patch_an_3p125g_b[] = {
	{0x21, 0x10, 0x6480},
	{0x21, 0x13, 0x0400},
	{0x21, 0x18, 0x6D02},
	{0x21, 0x1B, 0x424E},
	{0x21, 0x1D, 0x0002},
	{0x36, 0x1C, 0x1390},
	{0x36, 0x14, 0x003F},
	{0x36, 0x10, 0x0200},
	{0x28, 0x04, 0x0080},
	{0x28, 0x07, 0x1201},
	{0x28, 0x09, 0x0601},
	{0x28, 0x0B, 0x232C},
	{0x28, 0x0C, 0x9217},
	{0x28, 0x0F, 0x5B50},
	{0x28, 0x15, 0xE7F1},
	{0x28, 0x16, 0x0443},
	{0x28, 0x1D, 0xABB0},
	LAST
};

static __code const struct sds_patch_entry patch_an_1p25g[] = {
	{0x21, 0x10, 0x6480},
	{0x21, 0x13, 0x0400},
	{0x21, 0x18, 0x6D02},
	{0x21, 0x1B, 0x424E},
	{0x21, 0x1D, 0x0002},
	{0x36, 0x1C, 0x1390},
	{0x36, 0x14, 0x003F},
	{0x36, 0x10, 0x0300},
	{0x24, 0x04, 0x0080},
	{0x24, 0x07, 0x1201},
	{0x24, 0x09, 0x0601},
	{0x24, 0x0B, 0x232C},
	{0x24, 0x0C, 0x9217},
	{0x24, 0x0F, 0x5B50},
	{0x24, 0x15, 0xE7C1},
	{0x24, 0x16, 0x0443},
	{0x24, 0x1D, 0xABB0},
	LAST
};

static __code const struct sds_patch_entry patch_an_125m_a[] = {
	{0x21, 0x10, 0x6480},
	{0x21, 0x13, 0x0400},
	{0x21, 0x18, 0x6D02},
	{0x21, 0x1B, 0x424E},
	{0x21, 0x1D, 0x0002},
	{0x36, 0x1C, 0x1390},
	{0x26, 0x04, 0x0080},
	{0x26, 0x09, 0x0601},
	{0x26, 0x0B, 0x232C},
	{0x26, 0x0C, 0x9217},
	{0x26, 0x0F, 0x5B50},
	{0x26, 0x16, 0x0443},
	{0x26, 0x1D, 0xABB0},
	LAST
};

static __code const struct sds_patch_entry patch_an_125m_b[] = {
	{0x21, 0x10, 0x6480},
	{0x21, 0x13, 0x0400},
	{0x21, 0x18, 0x6D02},
	{0x21, 0x1B, 0x424E},
	{0x21, 0x1D, 0x0002},
	{0x36, 0x1C, 0x1390},
	{0x36, 0x14, 0x003F},
	{0x36, 0x10, 0x0300},
	{0x26, 0x04, 0x0080},
	{0x26, 0x07, 0x1201},
	{0x26, 0x09, 0x0601},
	{0x26, 0x0B, 0x232C},
	{0x26, 0x0C, 0x9217},
	{0x26, 0x0F, 0x5B50},
	{0x26, 0x15, 0xE7C1},
	{0x26, 0x16, 0x0443},
	{0x26, 0x1D, 0xABB0},
	LAST
};

static __code const struct sds_patch_entry patch_data_mac[] = {
	{0x06, 0x12, 0x5078},
	{0x07, 0x06, 0x9401},
	{0x07, 0x08, 0x9401},
	{0x07, 0x0A, 0x9401},
	{0x07, 0x0C, 0x9401},
	{0x1F, 0x0B, 0x0003},
	{0x06, 0x03, 0xC45C},
	{0x06, 0x1F, 0x2100},
	LAST
};

static void serdes_off(uint8_t sds) {

	sds_modify(sds, SDS_PAGE_FRC, SDS_REG_FRC, SDS_FRC_RX_EN_VAL_MASK | SDS_FRC_RX_EN_ON_MASK, SDS_FRC_RX_EN_VAL_MASK | SDS_FRC_RX_EN_ON_MASK);
	// Delay 20mS
	delay(4);
	sds_modify(sds, SDS_PAGE_FRC, SDS_REG_FRC, SDS_FRC_RX_EN_VAL_MASK | SDS_FRC_RX_EN_ON_MASK, SDS_FRC_RX_EN_ON_MASK);
	// Delay 50mS
	delay(10);

	sds_modify(sds, SDS_PAGE_FRC, SDS_REG_FRC, SDS_FRC_PDOWN_ON_MASK | SDS_FRC_PDOWN_VAL_MASK, SDS_FRC_PDOWN_ON_MASK);
	// Delay 20mS
	delay(4);
	sds_modify(sds, SDS_PAGE_FRC, SDS_REG_FRC, SDS_FRC_PDOWN_ON_MASK | SDS_FRC_PDOWN_VAL_MASK, SDS_FRC_PDOWN_ON_MASK | SDS_FRC_PDOWN_VAL_MASK);
	// Delay 50mS
	delay(10);

	sds_modify(sds, SDS_PAGE_FRC, SDS_REG_FRC, SDS_FRC_CMU_EN_ON_MASK | SDS_FRC_CMU_EN_VAL_MASK, SDS_FRC_CMU_EN_ON_MASK | SDS_FRC_CMU_EN_VAL_MASK);
	// Delay 20mS
	delay(4);
	sds_modify(sds, SDS_PAGE_FRC, SDS_REG_FRC, SDS_FRC_CMU_EN_ON_MASK | SDS_FRC_CMU_EN_VAL_MASK, SDS_FRC_CMU_EN_ON_MASK);
	// Delay 50mS
	delay(10);
}

static void serdes_on(uint8_t sds) {

	sds_modify(sds, SDS_PAGE_FRC, SDS_REG_FRC, SDS_FRC_CMU_EN_ON_MASK | SDS_FRC_CMU_EN_VAL_MASK, SDS_FRC_CMU_EN_ON_MASK);
	// Delay 20mS
	delay(4);
	sds_modify(sds, SDS_PAGE_FRC, SDS_REG_FRC, SDS_FRC_CMU_EN_ON_MASK | SDS_FRC_CMU_EN_VAL_MASK, SDS_FRC_CMU_EN_ON_MASK | SDS_FRC_CMU_EN_VAL_MASK);
	// Delay 50mS
	delay(10);
	sds_modify(sds, SDS_PAGE_FRC, SDS_REG_FRC, SDS_FRC_CMU_EN_ON_MASK | SDS_FRC_CMU_EN_VAL_MASK, 0);
	// Delay 20mS
	delay(4);

	sds_modify(sds, SDS_PAGE_FRC, SDS_REG_FRC, SDS_FRC_PDOWN_ON_MASK | SDS_FRC_PDOWN_VAL_MASK, SDS_FRC_PDOWN_ON_MASK | SDS_FRC_PDOWN_VAL_MASK);
	// Delay 20mS
	delay(4);
	sds_modify(sds, SDS_PAGE_FRC, SDS_REG_FRC, SDS_FRC_PDOWN_ON_MASK | SDS_FRC_PDOWN_VAL_MASK, SDS_FRC_PDOWN_ON_MASK);
	// Delay 50mS
	delay(10);
	sds_modify(sds, SDS_PAGE_FRC, SDS_REG_FRC, SDS_FRC_PDOWN_ON_MASK | SDS_FRC_PDOWN_VAL_MASK, 0);
	// Delay 20mS
	delay(4);

	sds_modify(sds, SDS_PAGE_FRC, SDS_REG_FRC, SDS_FRC_RX_EN_VAL_MASK | SDS_FRC_RX_EN_ON_MASK, SDS_FRC_RX_EN_ON_MASK);
	// Delay 20mS
	delay(4);
	sds_modify(sds, SDS_PAGE_FRC, SDS_REG_FRC, SDS_FRC_RX_EN_VAL_MASK | SDS_FRC_RX_EN_ON_MASK, SDS_FRC_RX_EN_VAL_MASK | SDS_FRC_RX_EN_ON_MASK);
	// Delay 50mS
	delay(10);
	sds_modify(sds, SDS_PAGE_FRC, SDS_REG_FRC, SDS_FRC_RX_EN_VAL_MASK | SDS_FRC_RX_EN_ON_MASK, 0);
	// Delay 50mS
	delay(10);
}

static void serdes_reset_x(uint8_t sds)
{
	print_string("\tReset_x SERDES\n");

	sds_modify(sds, 0x00, 0x00, BITU16(1), BITU16(1));
	// Delay 20mS
	delay(4);
	sds_modify(sds, 0x00, 0x00, BITU16(1), 0);
	// Delay 20mS
	delay(4);
	sds_modify(sds, 0x00, 0x00, BITU16(1), BITU16(1));
	// Delay 20mS
	delay(4);
}

static void serdes_reset_r(uint8_t sds)
{
	print_string("\tReset_r SERDES\n");

	sds_modify(sds, SDS_PAGE_FRC, SDS_REG_FRC, SDS_FRC_RX_EN_VAL_MASK | SDS_FRC_RX_EN_ON_MASK, SDS_FRC_RX_EN_VAL_MASK | SDS_FRC_RX_EN_ON_MASK);
	// Delay 20mS
	delay(4);
	sds_modify(sds, SDS_PAGE_FRC, SDS_REG_FRC, SDS_FRC_RX_EN_VAL_MASK | SDS_FRC_RX_EN_ON_MASK, SDS_FRC_RX_EN_ON_MASK);
	// Delay 20mS
	delay(4);
	sds_modify(sds, SDS_PAGE_FRC, SDS_REG_FRC, SDS_FRC_RX_EN_VAL_MASK | SDS_FRC_RX_EN_ON_MASK, SDS_FRC_RX_EN_VAL_MASK | SDS_FRC_RX_EN_ON_MASK);
	// Delay 20mS
	delay(4);
	sds_modify(sds, SDS_PAGE_FRC, SDS_REG_FRC, SDS_FRC_RX_EN_VAL_MASK | SDS_FRC_RX_EN_ON_MASK, 0);
	// Delay 20mS
	delay(4);
}

static __xdata uint8_t recovery_pending;

static void serdes_recover(uint8_t sds, __xdata enum sds_modes mode, __xdata bool configuring)
{
	uint16_t val;
	__bit baser = mode == SDS_10GBASER || mode == SDS_10G_USXGMII;
	uint8_t lane = 1 << sds;

	sds_read(sds, SDS_PAGE_FRC, SDS_REG_FRC);
	val = SFR_DATA_U16;
	if ((val & (SDS_FRC_RX_EN_VAL_MASK | SDS_FRC_RX_EN_ON_MASK)) == SDS_FRC_RX_EN_ON_MASK)
		goto clear_pending;

	if (baser) {
		if (configuring) {
			// Select the RX status read by subsequent polls.
			sds_modify(sds, 0x21, 0x00, BITU16(2), BITU16(2));
			sds_modify(sds, 0x36, 0x05, 0x7800, 0x4000);
			sds_write_v(sds, 0x1f, 0x02, 0x1f);
		}
		sds_read(sds, 0x1f, 0x15);
		if ((SFR_DATA_U16 & (BITU16(6) | BITU16(7))) != BITU16(6))
			goto inactive;

		sds_read(sds, SDS_PAGE_CTRL05, SDS_REG_CTRL05_10GR_STS);
		val = SFR_DATA_U16;
		if ((val & (SDS_CTRL05_10GR_STS_SYNC_OK | SDS_CTRL05_10GR_STS_LINK_OK |
			    SDS_CTRL05_10GR_STS_HI_BER)) ==
		    (SDS_CTRL05_10GR_STS_SYNC_OK | SDS_CTRL05_10GR_STS_LINK_OK))
			goto clear_pending;
	} else {
		sds_read(sds, SDS_PAGE_CTRL01, SDS_REG_CTRL01_XSG_STS);
		val = SFR_DATA_U16;
		if (!(val & SDS_CTRL01_XSG_STS_SIG_OK))
			goto inactive;
		if ((val & (SDS_CTRL01_XSG_STS_SYNC_OK | SDS_CTRL01_XSG_STS_LINK_OK)) ==
		    (SDS_CTRL01_XSG_STS_SYNC_OK | SDS_CTRL01_XSG_STS_LINK_OK))
			goto clear_pending;
	}

	// Give transient autonegotiation and hotplug states a second sample.
	if (!configuring && !(recovery_pending & lane)) {
		recovery_pending |= lane;
		return;
	}
	if (baser)
		serdes_reset_r(sds);
	else
		serdes_reset_x(sds);
	goto clear_pending;

inactive:
	if (configuring)
		print_string("No reset because not active\n");

clear_pending:
	recovery_pending &= ~lane;
}

static void serdes_apply_patch(uint8_t sds, __code const struct sds_patch_entry *__xdata patch)
{
	uint8_t idx = 0;
	while (patch[idx].page != 0xff) {
		sds_write_v(sds, patch[idx].page, patch[idx].reg, patch[idx].value);
		idx++;
	}
	print_byte(idx);
	write_char('\n');
}

static void serdes_an_patch(uint8_t sds, __xdata enum sds_modes interface)
{
	__code const struct sds_patch_entry *ptr;
	__bit use_patch_b = machine_detected.isN || (machine.sds_flags[sds] & SDS_USE_AN_PATCH_B);

	switch (interface) {
		case SDS_10G_QXGMII:
		case SDS_10GBASER:
		case SDS_10G_USXGMII:
			if (!use_patch_b) {
				print_string_no_syslog("Patch: patch_an_10p3125g_a: ");
				ptr = patch_an_10p3125g_a;
			} else {
				print_string_no_syslog("Patch: patch_an_10p3125g_b: ");
				ptr = patch_an_10p3125g_b;
			}
			break;
		case SDS_2G5_SGMII:
		case SDS_2500BASEX:
			if (!use_patch_b) {
				print_string_no_syslog("Patch: patch_an_3p125g_a: ");
				ptr = patch_an_3p125g_a;
			} else {
				print_string_no_syslog("Patch: patch_an_3p125g_b: ");
				ptr = patch_an_3p125g_b;
			}
			break;
		
		case SDS_SGMII:
		case SDS_1000BASEX:
			print_string_no_syslog("Patch: patch_an_1p25g: ");
			ptr = patch_an_1p25g;
			break;
		case SDS_100FX:
			if (!use_patch_b) {
				print_string_no_syslog("Patch: patch_an_125m_a: ");
				ptr = patch_an_125m_a;
			} else {
				print_string_no_syslog("Patch: patch_an_125m_b: ");
				ptr = patch_an_125m_b;
			}
			break;
		default:
			return;
	}

	serdes_apply_patch(sds, ptr);
}

void print_sds_mode(enum sds_modes interface) {
	__code const char * msg;
	switch (interface) {
		case SDS_OFF:
			msg = "OFF\n";
			break;
		case SDS_SGMII:
			msg = "SGMII\n";
			break;
		case SDS_1000BASEX:
			msg = "1000BX\n";
			break;
		case SDS_2G5_SGMII:
			msg = "2G5_SGMII\n";
			break;
		case SDS_2500BASEX:
			msg = "2500BASEX\n";
			break;
		case SDS_10GBASER:
			msg = "10GBASER\n";
			break;
		case SDS_10G_USXGMII:
			msg = "USXGMII\n";
			break;
		case SDS_10G_QXGMII:
			msg = "QXGMII\n";
			break;
		case SDS_100FX:
			msg = "100FX\n";
			break;
		default:
			msg = "UNKNOWN\n";
	}
	print_string(msg);
}

void sds_pcs_config(uint8_t sds, __xdata enum sds_modes interface, __xdata bool en_inband) __banked {
	recovery_pending &= ~(1 << sds);
	print_string("Set SDS: "); print_byte(sds);
    print_string(", mode: ");
	print_sds_mode(interface);

	reg_bit_clear(RTL837X_REG_SDS_MODES, sds == 1 ? RTL837X_REG_SDS_MODES_MAC8_8221_BIT : RTL837X_REG_SDS_MODES_MAC3_8221_BIT);
	
	serdes_off(sds);

	// Set USX_SUB_MODE
	reg_read_m(RTL837X_REG_SDS_MODES);
	// USX_SUB_MODE
	if (sds == 0) {
		// SDD0: 1f << 10
		sfr_data[2] &= ~(0x1f << 2);
		if (interface == SDS_10G_QXGMII) {
			sfr_data[2] |= (2 << 2);
			interface = 0x0d;
		}
	} else {
		// SDS1: 1f << 16
		sfr_data[1] &= ~(0x1f << 0);
		// SDS_10G_QXGMII is not supported for SDS1.
	}

	// Set interface
	if (sds == 0) {
		// SDD0: 1f << 0
		sfr_data[3] &= ~(0x1f << 0);
		sfr_data[3] |= (interface == SDS_OFF ? SDS_SGMII : interface) << 0;
	} else {
		// SDS1: 1f << 5
		sfr_data[3] &= ~(0x1f << 5);
		sfr_data[3] |= (interface << 5);
		sfr_data[2] &= ~(0x1f >> 3);
		sfr_data[2] |= (interface >> 3);
	}
	reg_write_m(RTL837X_REG_SDS_MODES);

	if (interface == SDS_OFF)
		return;

	// apply patch
	serdes_an_patch(sds, interface);
	print_string_no_syslog("Patch: patch_data_mac: ");
	serdes_apply_patch(sds, patch_data_mac);

#ifdef BOARD_SERDES_CONFIG
	machine_serdes_config(sds, interface);
#endif

	// delay 250mS
	delay(50);

	// Set Auto Negotiation Pause/AsymPause
	switch (interface) {
		case SDS_100FX:
			sds_modify(sds, SDS_PAGE_CTRL1F, SDS_REG_CTRL1F_REG05, BITU16(3) | BITU16(2), BITU16(3) | BITU16(2));
			// Set pause_bits
			sds_modify(sds, SDS_PAGE_CTRL02, SDS_REG_CTRL02_XSG_AN, SDS_CTRL02_XSG_AN_10_100_AsymmetricPause_MASK | SDS_CTRL02_XSG_AN_10_100_Pause_MASK, SDS_CTRL02_XSG_AN_10_100_AsymmetricPause_MASK | SDS_CTRL02_XSG_AN_10_100_Pause_MASK);
			break;
		case SDS_1000BASEX:
		case SDS_2500BASEX:
			sds_modify(sds, SDS_PAGE_CTRL1F, SDS_REG_CTRL1F_REG05, BITU16(3) | BITU16(2), BITU16(2));
			// Set pause_bits
			sds_modify(sds, SDS_PAGE_CTRL02, SDS_REG_CTRL02_XSG_AN, SDS_CTRL02_XSG_AN_1G_AsymmetricPause_MASK | SDS_CTRL02_XSG_AN_1G_Pause_MASK, SDS_CTRL02_XSG_AN_1G_AsymmetricPause_MASK | SDS_CTRL02_XSG_AN_1G_Pause_MASK);
		break;
		case SDS_10GBASER:
			sds_modify(sds, SDS_PAGE_CTRL1F, SDS_REG_CTRL1F_10GR_AN, SDS_CTRL1F_10GR_AN_AsymmetricPause_MASK | SDS_CTRL1F_10GR_AN_Pause_MASK, SDS_CTRL1F_10GR_AN_AsymmetricPause_MASK | SDS_CTRL1F_10GR_AN_Pause_MASK);
			break;
		default:
			break;
	}

	// Auto Negotiation
	switch (interface) {
		case SDS_SGMII:
		case SDS_2G5_SGMII:
		case SDS_1000BASEX:
		case SDS_2500BASEX:
			sds_modify(sds, SDS_PAGE_CTRL00, SDS_REG_CTRL00_REG02, SDS_CTRL00_REG02_XSG_SP_SDS_FRC_AN | SDS_CTRL00_REG02_XSG_SP_SDS_FRC_AN_EN, en_inband ? SDS_CTRL00_REG02_XSG_SP_SDS_FRC_AN | SDS_CTRL00_REG02_XSG_SP_SDS_FRC_AN_EN : SDS_CTRL00_REG02_XSG_SP_SDS_FRC_AN);
			if ((machine.sds_flags[sds] & SDS_SKIP_SGMII_REG04) &&
			    (interface == SDS_SGMII || interface == SDS_2G5_SGMII))
				break;
			sds_modify(sds, SDS_PAGE_CTRL00, SDS_REG_CTRL00_REG04, BITU16(2), BITU16(2));
			break;
		case SDS_10G_QXGMII:
		case SDS_10G_USXGMII:
			sds_modify(sds, SDS_PAGE_NWAY_AN, SDS_REG_NWAY_AN, 0xF, en_inband ? 0xF : 0);
			break;
		default:
			break;
	}

	serdes_on(sds);

	sds_modify(sds, SDS_PAGE_CTRL1F, SDS_REG_CTRL1F_REG00, 0xFFFF, 0xb);

	// delay 50mS
	delay(10);

	sds_modify(sds, SDS_PAGE_CTRL1F, SDS_REG_CTRL1F_REG00, 0xFFFF, 0x0);

	// delay 50mS
	delay(10);

	serdes_recover(sds, interface, true);
}

void sds_poll_recovery(void) __banked
{
	for (uint8_t sds = 0; sds < 2; sds++) {
		if (!(machine.sds_flags[sds] & SDS_RECOVER_LINK) ||
		    PHY_FAILED(sds ? MAC_SDS1 : MAC_SDS0))
			continue;
		if (machine.sds_settings[sds].usage == SDS_SFP && !sfp_ready(sds)) {
			recovery_pending &= ~(1 << sds);
			continue;
		}

		reg_read(RTL837X_REG_SDS_MODES);
		uint8_t mode = sds ? ((SFR_DATA_8 << 3) | (SFR_DATA_0 >> 5)) & 0x1f : SFR_DATA_0 & 0x1f;
		switch (mode) {
			case SDS_SGMII:
			case SDS_1000BASEX:
			case SDS_2G5_SGMII:
			case SDS_2500BASEX:
			case SDS_100FX:
			case SDS_10G_USXGMII:
			case SDS_10GBASER:
				serdes_recover(sds, mode, false);
				break;
			default:
				recovery_pending &= ~(1 << sds);
				break;
		}
	}
}
