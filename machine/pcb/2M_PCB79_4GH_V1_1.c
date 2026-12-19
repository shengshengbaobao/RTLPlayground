#define MACHINE_CHIPSET RTL8372
#include "machine_defs.h"

__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	.flash_sio = 1,
	.mac_flash_offset = 0x1FC000,
	// Front-panel ports 1 through 4 are wired to MACs 7 through 4.
	.log_to_phys_port = {NOP, NOP, NOP, NOP, 4, 3, 2, 1, NOP},
	.sds_settings[0].usage = SDS_UNUSED,
	.sds_settings[1].usage = SDS_UNUSED,
	.reset_pin = GPIO_NA,
	.high_leds = { .mux = LED_28_SYS | LED_29, .enable = LED_27 | LED_28_SYS | LED_29 },
	.led_sets = {
		{
			// The populated port LED uses channel 0 at every link speed.
			LEDS_2G5 | LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT,
			0, 0, 0,
		},
	},
	.led_mux_custom = 1,
	// Factory LED selectors. Unprogrammed pads are disabled in the pad mask.
	.led_mux = {
		0x00, 0x01, 0x04, 0x05, 0x08, 0x09, 0x0c, 0x3f, 0x0d, 0x10,
		0x11, 0x3f, 0x14, 0x3f, 0x3f, 0x15, 0x3f, 0x3f, 0x18, 0x3f,
		0x3f, 0x19, 0x3f, 0x3f, 0x1c, 0x1d, 0x20, 0x21,
	},
};

MACHINE_CUSTOM_INIT(
	reg_bit_set(RTL837X_REG_LED_GLB_ACTIVE, 29);

	// Restore the factory pad enables and pin functions.
	reg_read_m(RTL837X_REG_LED_GLB_IO_EN);
	sfr_mask_data(0, 0xff, 0x40);
	sfr_mask_data(1, 0xff, 0x97);
	sfr_mask_data(2, 0xff, 0x24);
	sfr_mask_data(3, 0x0f, 0x0f);
	reg_write_m(RTL837X_REG_LED_GLB_IO_EN);

	reg_read_m(RTL837X_PIN_MUX_0);
	sfr_mask_data(0, 0xff, 0xbf);
	sfr_mask_data(1, 0xff, 0x68);
	sfr_mask_data(2, 0xff, 0xdb);
	sfr_mask_data(3, 0x0f, 0);
	reg_write_m(RTL837X_PIN_MUX_0);
)
