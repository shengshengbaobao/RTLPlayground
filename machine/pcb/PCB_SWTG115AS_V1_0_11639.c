#define MACHINE_CHIPSET RTL8372
#include "machine_defs.h"

/*
 * PCB-SWTG115AS-V1.0-11639, sold as ZX-SWTG015AS: five 2.5G copper ports and one
 * 10G SFP+ cage. The hardware profile is the DX-1006N one, including the SDS0
 * RTL8221B initialization and the SDS1 module detection. Only LED set 0 differs,
 * so this board keeps its own board definition instead of linking to
 * DX_1006N.c.
 */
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
		// OEM SET0: 0x6548 = 0x0041017f, 0x6544[15:0] = 0x0044, extended
		// speed fields in 0x6528 are 0x001f000f.
		//
		// A copper port has two single-color LEDs, a green one next to an amber
		// one. The green LED is on LED0, the amber LED on LED2; LED1 and LED3 do
		// not drive a pad on this PCB. Every speed therefore lights exactly one
		// LED and blinks it with traffic: green at 2.5G, amber at 1G, 500M,
		// 100M and 10M.
		// The OEM dump drove LED0 with LEDS_LINK | LEDS_ACT for every speed and
		// put LEDS_1G | LEDS_LINK on LED2, so a 1G link lit the amber LED beside
		// the green one, and LED1 was configured but not wired. #22
		//
		// All multi-gigabit encodings are selected for the green LED, because
		// the 2.5G status may be reported as either plain 2G5 or a 2-pair
		// variant, and this keeps the extended nibble at the OEM value of 0xf
		// (0x6528 = 0x001f000f). No 5G or 10G link can occur on these copper
		// ports, so the extra bits are inert. This is the exact register state
		// verified on hardware with "regset 6548 00000141".
		{LEDS_10G | LEDS_TWO_PAIR_5G | LEDS_5G | LEDS_TWO_PAIR_2G5 |
		 LEDS_2G5 | LEDS_LINK | LEDS_ACT,
		 0,
		 LEDS_1G | LEDS_500M | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT,
		 0},
		// OEM SET1 (SFP+ cage), unchanged: 0x6540 = 0x0040017f,
		// 0x653c[15:0] = 0x0044.
		{0x000f017fUL, LEDS_10G | LEDS_LINK, LEDS_1G | LEDS_LINK, 0},
	},
};

MACHINE_CUSTOM_INIT(
	reg_bit_set(RTL837X_REG_LED_GLB_ACTIVE, 29);
)
