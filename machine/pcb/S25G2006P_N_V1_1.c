#define MACHINE_CHIPSET RTL8372
#include "machine_defs.h"
#include "rtl837x_phy.h"

static __code const struct rtl8261be_led_mode port_leds[] = {
	// The PHY drives the green 10G Link and yellow Link/Act lamps directly.
	{ 1, RTL8261BE_LED_10G, RTL8261BE_LED_LINK_EN },
	{ 2, RTL8261BE_LED_10G | RTL8261BE_LED_5G | RTL8261BE_LED_2G5 |
	     RTL8261BE_LED_1G | RTL8261BE_LED_100M,
	     RTL8261BE_LED_LINK_EN | RTL8261BE_LED_RX_ACT | RTL8261BE_LED_TX_ACT },
};

static __code const struct phy_settings_rtl8261be rtl8261be_settings = {
	.preserve_serdes_polarity = true,
	.led_count = sizeof(port_leds) / sizeof(port_leds[0]),
	.led_modes = port_leds,
};

__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	// Traffic and MAC learning from front-panel port 6 were observed on MAC3.
	.log_to_phys_port = {NOP, NOP, NOP, 6, 1, 2, 3, 4, 5},
	// The OEM SMI init uses wire addresses 0 on SDS0 and 1 on SDS1.
	.sds_settings[0] = EPHY_RTL8261BE(0, GPIO_NA, rtl8261be_settings),
	.sds_settings[1] = EPHY_RTL8261BE(1, GPIO_NA, rtl8261be_settings),
	.reset_pin = GPIO_NA,
	.high_leds = { .mux = LED_28_SYS | LED_29, .enable = LED_27 | LED_28_SYS | LED_29 },
	.led_mux_custom = 1,
	// The OEM boot calls the LED initializer at 0xb9f5 via trampoline 0x01ab.
	// Slots not enabled by that initializer use the disconnected selector.
	.led_mux = {
		0x0c, 0x01, 0x04, 0x10, 0x11,
		0x09, 0x14, 0x3f, 0x15, 0x10,
		0x18, 0x3f, 0x19, 0x3f, 0x3f,
		0x15, 0x3f, 0x3f, 0x1c, 0x3f,
		0x3f, 0x1d, 0x3f, 0x3f, 0x1c,
		0x21, 0x20, 0x21,
	},
	.port_led_set = {0, 0, 0, 1, 0, 0, 0, 0, 1},
	.led_sets = {
		{LEDS_2G5 | LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT,
		 LEDS_2G5 | LEDS_LINK},
		{LEDS_10G | LEDS_5G | LEDS_2G5 | LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT,
		 LEDS_10G | LEDS_LINK},
	},
};

MACHINE_CUSTOM_INIT(
	// OEM settings for the pad GPIO mux and LED driver enables.
	reg_read_m(RTL837X_PIN_MUX_0);
	sfr_mask_data(3, 0x0f, 0x00);
	sfr_mask_data(2, 0xff, 0xdb);
	sfr_mask_data(1, 0xff, 0x68);
	sfr_mask_data(0, 0xff, 0x80);
	reg_write_m(RTL837X_PIN_MUX_0);

	reg_read_m(RTL837X_REG_LED_GLB_IO_EN);
	sfr_mask_data(3, 0x0f, 0x0f);
	sfr_mask_data(2, 0xff, 0x24);
	sfr_mask_data(1, 0xff, 0x97);
	sfr_mask_data(0, 0xff, 0x7f);
	reg_write_m(RTL837X_REG_LED_GLB_IO_EN);

	// Match OEM LED mode fields 12:9, 8:5 and 4:3, preserving the SYS LED state.
	reg_read_m(RTL837X_REG_LED_MODE);
	sfr_mask_data(1, 0x1f, 0x04);
	sfr_mask_data(0, 0xf8, 0x30);
	reg_write_m(RTL837X_REG_LED_MODE);
)
