#define MACHINE_CHIPSET RTL8373
#include "machine_defs.h"

__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	.log_to_phys_port = {2, 1, 4, 3, 5, 6, 7, 8, 9},
	.sds_settings[0] = EPHY_RTL8224(GPIO_NA),
	// Front-panel port 9
	.sds_settings[1].usage = SDS_SFP,
	// GPIO38 is low with the module inserted on the HYWS SGT0108S board in issue #5.
	.sds_settings[1].sds_settings_t.sfp.pin_detect = GPIO38,
	.sds_settings[1].sds_settings_t.sfp.pin_los = GPIO_NA,
	.sds_settings[1].sds_settings_t.sfp.pin_tx_disable = GPIO_NA,
	.sds_settings[1].sds_settings_t.sfp.i2c = I2CBUS(GPIO39_I2C_SDA4, GPIO40_I2C_SCL3_MDC1),
	.reset_pin = GPIO_NA,
	/* Use single I/O as on the V1.03 reference board. */
	.flash_sio = 1,
	.high_leds = { .mux = 0, .enable = 0 },
	.port_led_set = { 0, 0, 0, 0, 0, 0, 0, 0, 1 },
	.led_sets = {
		{ /* RJ45: Blue LED */
			LEDS_2G5 | LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT,
			/* White LED */
			LEDS_2G5 | LEDS_LINK,
			0,
			0
		},
		{ /* SFP: Blue activity LED and white 10G link LED */
			LEDS_10G | LEDS_2G5 | LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT,
			LEDS_10G | LEDS_LINK,
			0,
			0
		},
	},
};
