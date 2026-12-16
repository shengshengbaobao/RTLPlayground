#define MACHINE_CHIPSET RTL8372
#include "machine_defs.h"

__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	.flash_sio = 1,
	.mdi_cfg = MDI_CFG_KEEP_RESET,
	.sds_flags = {0, SDS_USE_AN_PATCH_B | SDS_RECOVER_LINK},
	// Ports 1-4 are RTL8372N internal copper PHYs (MAC 4-7).
	// Port 5 is external RTL8221B on SDS1 (MAC 8), MDIO address 0.
	.log_to_phys_port = {NOP, NOP, NOP, NOP, 1, 2, 3, 4, 5},
	.sds_settings[0].usage = SDS_UNUSED,
	.sds_settings[1] = EPHY_RTL8221B(PHY_ADDR_RTL8221B_DEFAULT, GPIO_NA),
	.reset_pin = GPIO_NA,
	.high_leds = {
		.mux = LED_28_SYS | LED_29,
		.enable = LED_28_SYS | LED_29,
	},
	.led_sets = {
		{
			// Single green LED per port: 10M/100M/1G/2.5G Link + Activity
			LEDS_10G | LEDS_TWO_PAIR_5G | LEDS_5G | LEDS_TWO_PAIR_2G5 |
			LEDS_2G5 | LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT,
			0, 0, 0,
		},
	},
	// LED pad mux extracted from stock SE105M 1.0.0 R firmware (func 0xB998):
	// pad 4 -> port 4 led 0 (0x10), pad 8 -> port 5 led 0 (0x14),
	// pad 12 -> port 6 led 0 (0x18), pad 21 -> port 7 led 0 (0x1c),
	// pad 26 -> port 8 led 0 (0x20).
	.led_mux_custom = 1,
	.led_mux = {
		0x3f, 0x3f, 0x3f, 0x3f, 0x10, 0x3f, 0x3f,
		0x3f, 0x14, 0x3f, 0x3f, 0x3f, 0x18, 0x3f,
		0x3f, 0x3f, 0x3f, 0x3f, 0x3f, 0x3f, 0x3f,
		0x1c, 0x3f, 0x3f, 0x3f, 0x3f, 0x20, 0x3f,
	},
};

MACHINE_CUSTOM_INIT(
	// Stock firmware LED active polarity: pads 4,8,21,26 active-high; pad 12 active-low
	reg_bit_set(RTL837X_REG_LED_GLB_ACTIVE, 4);
	reg_bit_set(RTL837X_REG_LED_GLB_ACTIVE, 8);
	reg_bit_clear(RTL837X_REG_LED_GLB_ACTIVE, 12);
	reg_bit_set(RTL837X_REG_LED_GLB_ACTIVE, 21);
	reg_bit_set(RTL837X_REG_LED_GLB_ACTIVE, 26);

	// Stock firmware LED IO enable: set bits [29:0] = 0x34201110, preserve [31:30]
	reg_read_m(RTL837X_REG_LED_GLB_IO_EN);
	sfr_mask_data(0, 0xff, 0x10);
	sfr_mask_data(1, 0xff, 0x11);
	sfr_mask_data(2, 0xff, 0x20);
	sfr_mask_data(3, 0x3f, 0x34);
	reg_write_m(RTL837X_REG_LED_GLB_IO_EN);

	// Stock firmware PIN_MUX_0: set bits [29:0] = 0x3bdfeeef, preserve [31:30]
	reg_read_m(RTL837X_PIN_MUX_0);
	sfr_mask_data(0, 0xff, 0xef);
	sfr_mask_data(1, 0xff, 0xee);
	sfr_mask_data(2, 0xff, 0xdf);
	sfr_mask_data(3, 0x3f, 0x3b);
	reg_write_m(RTL837X_PIN_MUX_0);
)
