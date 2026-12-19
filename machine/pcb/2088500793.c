#define MACHINE_CHIPSET RTL8372
#include "machine_defs.h"

__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	// The V2 dump has no MAC at the SE106 factory offset. Use the chip ID.
	.mac_flash_offset = 0,
	// Provisional pair order based on Mercury 2088501190.
	.mdi_cfg = MDI_CFG(MDI_SWAPPED, MDI_SWAPPED, MDI_STRAIGHT, MDI_STRAIGHT),
	// SDS0 serves copper port 5. SDS1 serves the SFP+ cage.
	.log_to_phys_port = {NOP, NOP, NOP, 5, 1, 2, 3, 4, 6},
	.sds_settings[0] = EPHY_RTL8221B(1, GPIO_NA),
	.sds_settings[1].usage = SDS_SFP,
	// SFP sideband wiring follows the DX-1006N reference pending board validation.
	.sds_settings[1].sds_settings_t.sfp.pin_detect = GPIO30_ACL_BIT3_EN,
	.sds_settings[1].sds_settings_t.sfp.pin_los = GPIO37,
	.sds_settings[1].sds_settings_t.sfp.pin_tx_disable = GPIO_NA,
	.sds_settings[1].sds_settings_t.sfp.i2c = I2CBUS(GPIO39_I2C_SDA4, GPIO40_I2C_SCL3_MDC1),
	.reset_pin = GPIO_NA,
	.high_leds = { .mux = LED_28_SYS | LED_29, .enable = LED_27 | LED_28_SYS | LED_29 },
	.port_led_set = {[MAC_SDS1] = 1},
	.led_sets = {
		{LEDS_2G5 | LEDS_LINK | LEDS_ACT,
		 LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT, 0, 0},
		{LEDS_10G | LEDS_LINK | LEDS_ACT,
		 LEDS_2G5 | LEDS_1G | LEDS_100M | LEDS_LINK | LEDS_ACT, 0, 0},
	},
	// Stock five-copper LED table at flash offsets 0xbd51-0xc051.
	.led_mux_custom = 1,
	.led_mux = {0x3f, 0x0c, 0x0d, 0x3f, 0x10, 0x11, 0x14, 0x3f,
		    0x15, 0x3f, 0x3f, 0x3f, 0x18, 0x3f, 0x3f, 0x19,
		    0x3f, 0x3f, 0x1c, 0x3f, 0x3f, 0x1d, 0x3f, 0x3f,
		    0x3f, 0x3f, 0x20, 0x21},
};

MACHINE_CUSTOM_INIT(
	// Only the two SFP LED outputs are inverted. Preserve unrelated pads.
	reg_read_m(RTL837X_REG_LED_GLB_ACTIVE);
	sfr_mask_data(3, 0x0c, 0x0c);
	sfr_mask_data(2, 0x24, 0);
	sfr_mask_data(1, 0x91, 0);
	sfr_mask_data(0, 0x76, 0);
	reg_write_m(RTL837X_REG_LED_GLB_ACTIVE);
	reg_read_m(RTL837X_REG_LED_GLB_IO_EN);
	sfr_mask_data(3, 0x3f, 0x3c);
	sfr_mask_data(2, 0xff, 0x24);
	sfr_mask_data(1, 0xff, 0x91);
	sfr_mask_data(0, 0xff, 0x76);
	reg_write_m(RTL837X_REG_LED_GLB_IO_EN);
)
