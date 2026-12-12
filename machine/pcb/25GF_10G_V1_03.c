#define MACHINE_CHIPSET RTL8373
#include "machine_defs.h"

__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	.log_to_phys_port = {2, 1, 4, 3, 5, 6, 7, 8, 9},
	.sds_settings[0] = EPHY_RTL8224(GPIO_NA),
	// SFP port
	.sds_settings[1].usage = SDS_SFP,
	.sds_settings[1].sds_settings_t.sfp.pin_detect = GPIO38,
	.sds_settings[1].sds_settings_t.sfp.pin_los = GPIO37,
	.sds_settings[1].sds_settings_t.sfp.pin_tx_disable = GPIO_NA,
	.sds_settings[1].sds_settings_t.sfp.i2c = I2CBUS( GPIO39_I2C_SDA4, GPIO40_I2C_SCL3_MDC1 ),
	.reset_pin = GPIO_NA,
	/* The fitted H25S40 does not work in DIO mode on this board, so read the flash
	 * with single-IO; see doc/devices/25GF_10G_V1.03.md. */
	.flash_sio = 1,
	/* SYS LED on GPIO28: mux bit must stay 0 (LED function), only the IO
	 * enable bit is set. LED_27 enable drives LED pad 27 (the SFP 10G LED). */
	.high_leds = { .mux = 0, .enable = LED_27 | LED_28_SYS },
	.port_led_set = { 0, 0, 0, 0, 0, 0, 0, 0, 1 },
	.led_sets = {
		{ /* RJ45: f0 drives the physical white LED (2.5G), f1 the blue one
			 * (1G or lower L/A), matching the case labeling */
			LEDS_2G5 | LEDS_LINK,
			LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT,
			0,
			0
		}, { /* SFP: 1G/2.5G L/A LED, 10G LED (per case labeling) */
			LEDS_2G5 | LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT,
			LEDS_10G | LEDS_LINK,
			0,
			0
		}
	},
	/* Measured pad wiring (see doc/devices/25GF_10G_V1.03.md): each RJ45 port
	 * has its white LED on the first and its blue LED on the second pad of its
	 * pair; SFP LEDs on pads 26 (func 0) and 27 (func 1). All other pads are
	 * unpopulated (0x3f = off). Values are (logical_port << 2) | function. */
	.led_mux_custom = 1,
	.led_mux = {0x04, 0x05, 0x00, 0x01, 0x0c, 0x0d, 0x08, 0x3f,
				0x09, 0x10, 0x11, 0x3f, 0x14, 0x3f, 0x3f, 0x15,
				0x3f, 0x3f, 0x18, 0x3f, 0x3f, 0x19, 0x3f, 0x3f,
				0x1c, 0x1d, 0x20, 0x21},
};
