#define MACHINE_CHIPSET RTL8372
#include "machine_defs.h"
#include "phy.h"

__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	.flash_sio = 1,
	// SDS0 serves the fifth copper port and SDS1 serves the SFP+ cage.
	.log_to_phys_port = {NOP, NOP, NOP, 5, 1, 2, 3, 4, 6},
	.sds_settings[0] = EPHY_RTL8221B(PHY_ADDR_RTL8221B_DEFAULT, GPIO_NA),
	.sds_flags[0] = SDS_SKIP_SGMII_REG04,
	.sds_settings[1].usage = SDS_SFP,
	.sds_settings[1].sds_settings_t.sfp.pin_detect = GPIO50_I2C_SCL2_UART1_TX,
	.sds_settings[1].sds_settings_t.sfp.pin_los = GPIO51_I2C_SDA2_UART1_RX,
	.sds_settings[1].sds_settings_t.sfp.pin_tx_disable = GPIO_NA,
	.sds_settings[1].sds_settings_t.sfp.i2c = I2CBUS(GPIO47_I2C_SDA0, GPIO46_I2C_SCL0),
	.reset_pin = GPIO_NA,
	.high_leds = { .mux = LED_27 | LED_29, .enable = LED_29 },
	.port_led_set = {0, 0, 0, 0, 0, 0, 0, 0, 1},
	.led_sets = {
		// Factory LED registers 0x6548/0x6540, 0x6544/0x653c and 0x6528.
		{0x000f017fUL, LEDS_1G | LEDS_LINK, LEDS_2G5 | LEDS_LINK, 0},
		{0x000f017fUL, LEDS_10G | LEDS_LINK, LEDS_1G | LEDS_LINK, 0},
	},
};

MACHINE_CUSTOM_INIT(
	reg_bit_set(RTL837X_REG_LED_GLB_ACTIVE, 29);

	// The factory init selects the alternate function for pads 0 through 8.
	reg_read_m(RTL837X_REG_LED_GLB_IO_EN);
	sfr_mask_data(0, 0xff, 0);
	sfr_mask_data(1, 0x01, 0);
	reg_write_m(RTL837X_REG_LED_GLB_IO_EN);

	reg_read_m(RTL837X_PIN_MUX_0);
	sfr_mask_data(0, 0xff, 0xff);
	sfr_mask_data(1, 0x01, 0x01);
	reg_write_m(RTL837X_PIN_MUX_0);
)

// Adapted from coolsnowwolf/RTLPlayground 89d4e610.
// Port 5 uses MAC3 for data and MAC8 for MDIO. The OEM V3.0.2
// revision-9 branch at 0xd944d calls 0xd7b1a (issue #32).
static const __code uint16_t rtl8221b_sds_fw[] = {
	0xe005, 0xe007, 0xe01b, 0xe072, 0xe080, 0xc602, 0xbe00, 0x5cfc,
	0xc113, 0x6380, 0x1316, 0xf004, 0x1304, 0xf002, 0xe002, 0xc10b,
	0xc009, 0x9900, 0xc10a, 0x9902, 0xc104, 0xc002, 0xb800, 0x5e6a,
	0xebe6, 0xde20, 0xd455, 0xd433, 0x8020, 0x1704, 0xf003, 0xc04f,
	0xe04c, 0xc0f7, 0xc14d, 0x9900, 0x49d1, 0xf104, 0x49ef, 0xf102,
	0xe00c, 0x49da, 0xf106, 0x49d2, 0xf108, 0x49d3, 0xf106, 0xe009,
	0x1816, 0x4198, 0x1a05, 0xe02e, 0x181f, 0x1a00, 0x4198, 0xe010,
	0x1804, 0x4198, 0x1a04, 0xe001, 0xc034, 0xe815, 0x4813, 0xe81b,
	0xc031, 0xe811, 0x481c, 0x489d, 0x4816, 0xe815, 0xe01b, 0xc029,
	0xe80a, 0x4893, 0xe810, 0xc026, 0xe806, 0x489c, 0x489d, 0x4816,
	0xe80a, 0xe010, 0x9890, 0x1801, 0x988e, 0x708e, 0x4980, 0xf1fe,
	0x7194, 0xff80, 0x9992, 0x1803, 0x988e, 0x708e, 0x4980, 0xf1fe,
	0xff80, 0xc011, 0xc111, 0x9900, 0xc010, 0x7100, 0x4895, 0x4896,
	0x4897, 0x4898, 0x9900, 0xc002, 0xb800, 0x5e24, 0x5d6a, 0x0002,
	0x003f, 0x0040, 0xe86c, 0xa000, 0xb408, 0xc00e, 0x7100, 0x4894,
	0x9900, 0x181f, 0x0801, 0x1000, 0xf1fe, 0x7196, 0x4890, 0x9996,
	0xc002, 0xb800, 0x5d38, 0xd600, 0x9996, 0xc00b, 0x7100, 0x4991,
	0xf005, 0xc0fa, 0x7100, 0x4814, 0x9900, 0xc002, 0xb800, 0x5f9c,
	0xe908,
};

static const __code uint16_t rtl8221b_sds_cfg[] = {
	0x8000, 0x5cca, 0x5e68, 0x5d66, 0x5d32, 0x5f9a
};

#pragma codeseg BANK5

bool machine_phy_init(uint8_t mac) __banked
{
	if (mac != MAC_SDS0)
		return false;
	phy_read(mac, PHY_MMD_PMAPMD, 2);
	if (SFR_DATA_U16 != 0x001c)
		return false;
	phy_read(mac, PHY_MMD_PMAPMD, 3);
	// Revision 10 uses the normal PHY setup without the revision 9 program.
	if (SFR_DATA_U16 == 0xc84a)
		return true;
	if (SFR_DATA_U16 != 0xc849)
		return false;

	uint8_t retry;
	for (retry = 0; retry < 100; retry++) {
		phy_read(mac, PHY_MMD31, 0xa420);
		if ((SFR_DATA_U16 & 3) == 3 && SFR_DATA_U16 != 0xffff)
			break;
		delay(1);
	}
	if (retry == 100) {
		print_string("RTL8221B A420 timeout\n");
		return false;
	}
	print_string("RTL8221B c849 SDS FW start\n");
	phy_write(mac, PHY_MMD30, 0x7e24, 0);
	for (uint8_t i = 0; i < sizeof(rtl8221b_sds_fw) / sizeof(rtl8221b_sds_fw[0]); i++)
		phy_write(mac, PHY_MMD30, 0x7c00 + i, rtl8221b_sds_fw[i]);
	for (uint8_t i = 0; i < sizeof(rtl8221b_sds_cfg) / sizeof(rtl8221b_sds_cfg[0]); i++)
		phy_write(mac, PHY_MMD30, 0x7e13 + i, rtl8221b_sds_cfg[i]);
	phy_write(mac, PHY_MMD30, 0x7e24, 0x001f);
	phy_read(mac, PHY_MMD30, 0x7e24);
	uint16_t control = SFR_DATA_U16;
	print_string("SDS FW 7e24=");
	print_byte(control >> 8);
	print_byte(control);
	write_char('\n');
	if (control == 0xffff || (control & 0x1f) != 0x1f)
		return false;

	for (uint8_t i = 0; i < sizeof(rtl8221b_sds_fw) / sizeof(rtl8221b_sds_fw[0]); i++) {
		phy_read(mac, PHY_MMD30, 0x7c00 + i);
		if (SFR_DATA_U16 != rtl8221b_sds_fw[i]) {
			print_string("SDS FW readback mismatch at 7c");
			print_byte(i);
			write_char('\n');
			// The data window might be write-only after activation.
			return true;
		}
	}
	print_string("SDS FW 145 words verified\n");
	return true;
}
