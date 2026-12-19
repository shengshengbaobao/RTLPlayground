#define MACHINE_CHIPSET RTL8372
#include "machine_defs.h"

__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	.flash_sio = 1,
	// SDS0 serves the fifth copper port, SDS1 the SFP+ cage.
	.log_to_phys_port = {NOP, NOP, NOP, 5, 1, 2, 3, 4, 6},
	.sds_settings[0] = EPHY_RTL8221B(PHY_ADDR_RTL8221B_DEFAULT, GPIO_NA),
	.sds_flags[0] = SDS_SKIP_SGMII_REG04,
	.sds_settings[1].usage = SDS_SFP,
	.sds_settings[1].sds_settings_t.sfp.pin_detect = GPIO30_ACL_BIT3_EN,
	.sds_settings[1].sds_settings_t.sfp.pin_los = GPIO37,
	.sds_settings[1].sds_settings_t.sfp.pin_tx_disable = GPIO_NA,
	.sds_settings[1].sds_settings_t.sfp.i2c = I2CBUS(GPIO39_I2C_SDA4, GPIO40_I2C_SCL3_MDC1),
	.reset_pin = GPIO_NA,
	.high_leds = { .mux = LED_27 | LED_29, .enable = LED_29 },
	.port_led_set = {0, 0, 0, 0, 0, 0, 0, 0, 1},
	.led_sets = {
		// OEM SET0: 0x6548 = 0x0041017f, 0x6544[15:0] = 0x0044.
		{0x000f017fUL, LEDS_2G5 | LEDS_LINK, LEDS_1G | LEDS_LINK, 0},
		// OEM SET1: 0x6540 = 0x0040017f, 0x653c[15:0] = 0x0044.
		// The extended speed fields in 0x6528 are 0x001f000f.
		{0x000f017fUL, LEDS_10G | LEDS_LINK, LEDS_1G | LEDS_LINK, 0},
	},
};

MACHINE_CUSTOM_INIT(
	reg_bit_set(RTL837X_REG_LED_GLB_ACTIVE, 29);
)
