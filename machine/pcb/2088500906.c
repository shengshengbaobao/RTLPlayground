#define MACHINE_CHIPSET RTL8373
#include "machine_defs.h"

__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	.mac_flash_offset = 0x1fc000,
	.mdi_cfg = MDI_CFG_KEEP_RESET,
	.rtl8224_mdi_cfg = MDI_CFG(MDI_SWAPPED, MDI_SWAPPED, MDI_STRAIGHT, MDI_STRAIGHT),
	.log_to_phys_port = {1, 2, 3, 4, 5, 6, 7, 8, 9},
	.sds_settings[0] = EPHY_RTL8224(GPIO36_PWM_OUT),
	// The QXGMII link to the RTL8224N uses normal RX polarity.
	.sds_flags[0] = SDS_SKIP_N_POLARITY,
	// The SFP+ lane uses normal RX polarity too. Verified against a PB-2132
	// (RTL8373N) running the same firmware: its SDS1 polarity is 0 and a
	// passive DAC links at 10G; SE109 Pro had 0x2000 and stayed down.
	.sds_flags[1] = SDS_SKIP_N_POLARITY,
	.sds_settings[1].usage = SDS_SFP,
	.sds_settings[1].sds_settings_t.sfp = {
		.pin_detect = GPIO37,
		.pin_los = GPIO_NA,
		.pin_tx_disable = GPIO38,
		.i2c = I2CBUS(GPIO47_I2C_SDA0, GPIO46_I2C_SCL0),
		.tx_disable_until_ready = true,
	},
	.reset_pin = GPIO30_ACL_BIT3_EN,
	.high_leds = { .mux = LED_27 | LED_28_SYS, .enable = LED_27 | LED_28_SYS },
	.port_led_set = {[MAC_SDS1] = 1},
	.led_sets = {
		{ /* RJ45 green at 2.5G, yellow at lower rates */
			LEDS_2G5 | LEDS_LINK | LEDS_ACT,
			LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT,
			0, 0,
		},
		{ /* SFP+ green at 10G, yellow at lower rates */
			LEDS_10G | LEDS_LINK | LEDS_ACT,
			LEDS_2G5 | LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT,
			0, 0,
		},
	},
	.led_mux_custom = 1,
	.led_mux = {
		0x00, 0x01, 0x04, 0x05, 0x08, 0x09, 0x0c, 0x3f, 0x0d, 0x10,
		0x11, 0x3f, 0x14, 0x3f, 0x3f, 0x15, 0x3f, 0x3f, 0x18, 0x3f,
		0x3f, 0x19, 0x3f, 0x3f, 0x1c, 0x1d, 0x20, 0x21,
	},
};

MACHINE_CUSTOM_INIT(
	// Keep the board's GPIO39 reset output at its stock idle level.
	reg_bit_set(RTL837X_REG_GPIO_32_63_OUTPUT, GPIO39_I2C_SDA4 - 32);
	reg_bit_set(RTL837X_REG_GPIO_32_63_DIRECTION, GPIO39_I2C_SDA4 - 32);
	reg_bit_set(RTL837X_PIN_MUX_1, 29);

	// Apply the stock active-level bits for the populated port LED pads.
	reg_read_m(RTL837X_REG_LED_GLB_ACTIVE);
	sfr_mask_data(0, 0x7f, 0x09);
	sfr_mask_data(1, 0x97, 0x00);
	sfr_mask_data(2, 0x24, 0x00);
	sfr_mask_data(3, 0x0f, 0x04);
	reg_write_m(RTL837X_REG_LED_GLB_ACTIVE);

	// Enable the populated port LED pads, the system LED and global LED output.
	REG_SET(RTL837X_REG_LED_GLB_IO_EN, 0x5f24977fUL);
)
