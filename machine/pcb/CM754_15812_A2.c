#define MACHINE_CHIPSET RTL8373
#include "machine_defs.h"

__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	.flash_sio = 1,
	.log_to_phys_port = {1, 2, 3, 4, 5, 6, 7, 8, 9},
	.sds_settings[0] = EPHY_RTL8224(GPIO36_PWM_OUT),
	.sds_settings[1].usage = SDS_SFP,
	.sds_settings[1].sds_settings_t.sfp.pin_detect = GPIO38,
	.sds_settings[1].sds_settings_t.sfp.pin_los = GPIO_NA,
	.sds_settings[1].sds_settings_t.sfp.pin_tx_disable = GPIO_NA,
	.sds_settings[1].sds_settings_t.sfp.i2c = I2CBUS(GPIO39_I2C_SDA4, GPIO40_I2C_SCL3_MDC1),
	.reset_pin = GPIO48_I2C_SCL1,
	.high_leds = { .mux = LED_28_SYS | LED_29, .enable = LED_27 | LED_28_SYS | LED_29 },
	.port_led_set = {0, 0, 0, 0, 0, 0, 0, 0, 1},
	.led_sets = {
		{
			LEDS_2G5 | LEDS_LINK | LEDS_ACT,
			LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT,
			0, 0,
		},
		{
			LEDS_10G | LEDS_LINK | LEDS_ACT,
			LEDS_2G5 | LEDS_1G | LEDS_100M | LEDS_LINK | LEDS_ACT,
			0, 0,
		},
	},
	.led_mux_custom = 1,
	// A2 factory table for ASIC ports 0 through 8.
	.led_mux = {
		0x00, 0x01, 0x04, 0x05, 0x08, 0x09, 0x0c, 0x3f, 0x0d, 0x10,
		0x11, 0x3f, 0x14, 0x3f, 0x3f, 0x15, 0x3f, 0x3f, 0x18, 0x3f,
		0x3f, 0x19, 0x3f, 0x3f, 0x1c, 0x1d, 0x20, 0x21,
	},
};

MACHINE_CUSTOM_INIT(
	// Match the factory polarity on the 16 RJ45 LED pads only.
	// The two-color LEDs show green at 2.5G and orange at lower rates.
	reg_read_m(RTL837X_REG_LED_GLB_ACTIVE);
	sfr_mask_data(0, 0x7f, 0);
	sfr_mask_data(1, 0x97, 0);
	sfr_mask_data(2, 0x24, 0);
	sfr_mask_data(3, 0x03, 0);
	reg_write_m(RTL837X_REG_LED_GLB_ACTIVE);

	REG_SET(RTL837X_REG_LED_GLB_IO_EN, 0x7f24977fUL);
	reg_read_m(RTL837X_PIN_MUX_0);
	sfr_mask_data(0, 0xff, 0x80);
	sfr_mask_data(1, 0xff, 0x68);
	sfr_mask_data(2, 0xff, 0xdb);
	sfr_mask_data(3, 0x3f, 0x30);
	reg_write_m(RTL837X_PIN_MUX_0);
)
