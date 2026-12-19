#define MACHINE_CHIPSET RTL8372
#include "machine_defs.h"

__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	.flash_sio = 1,
	.log_to_phys_port = {NOP, NOP, NOP, 5, 1, 2, 3, 4, 6},
	.sds_settings[0] = EPHY_RTL8221B(PHY_ADDR_RTL8221B_DEFAULT, GPIO_NA),
	// Port 6. SDS1 GPIO and I2C assignments follow the 5+1 reference.
	.sds_settings[1].usage = SDS_SFP,
	.sds_settings[1].sds_settings_t.sfp.pin_detect = GPIO38,
	.sds_settings[1].sds_settings_t.sfp.pin_los = GPIO_NA,
	.sds_settings[1].sds_settings_t.sfp.pin_tx_disable = GPIO_NA,
	.sds_settings[1].sds_settings_t.sfp.i2c = I2CBUS(GPIO39_I2C_SDA4, GPIO40_I2C_SCL3_MDC1),
	.reset_pin = GPIO_NA,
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
			LEDS_2G5 | LEDS_1G | LEDS_LINK | LEDS_ACT,
			0, 0,
		},
	},
	.led_mux_custom = 1,
	// Factory LED table covering the five copper MACs and the SDS1 uplink.
	.led_mux = {
		0x0c, 0x0d, 0x04, 0x10, 0x11, 0x09, 0x14, 0x3f, 0x15, 0x10,
		0x18, 0x3f, 0x19, 0x3f, 0x3f, 0x15, 0x3f, 0x3f, 0x1c, 0x3f,
		0x3f, 0x1d, 0x3f, 0x3f, 0x1c, 0x20, 0x21, 0x21,
	},
};

MACHINE_CUSTOM_INIT(
	REG_SET(RTL837X_REG_LED_GLB_IO_EN, 0x7f24977fUL);
	reg_read_m(RTL837X_PIN_MUX_0);
	sfr_mask_data(0, 0xff, 0x80);
	sfr_mask_data(1, 0xff, 0x68);
	sfr_mask_data(2, 0xff, 0xdb);
	sfr_mask_data(3, 0x3f, 0x30);
	reg_write_m(RTL837X_PIN_MUX_0);
)
