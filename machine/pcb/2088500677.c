#define MACHINE_CHIPSET RTL8372
#include "machine_defs.h"

__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	.flash_sio = 1,
	.mdi_cfg = MDI_CFG_KEEP_RESET,
	.sds_flags = {SDS_USE_AN_PATCH_B | SDS_RECOVER_LINK,
		      SDS_USE_AN_PATCH_B | SDS_RECOVER_LINK},
	.log_to_phys_port = {NOP, NOP, NOP, 5, 1, 2, 3, 4, 6},
	.sds_settings[0] = EPHY_RTL8221B(1, GPIO_NA),
	.gpio_exp = {
		.addr = 0x21,
		.i2c = I2CBUS(GPIO49_I2C_SDA1, GPIO48_I2C_SCL1),
		.out = {0x60, 0x00},
		.dir = {0x97, 0x83},
	},
	.sds_settings[1].usage = SDS_SFP,
	.sds_settings[1].sds_settings_t.sfp.pin_detect = GPIO_EXP(4),
	.sds_settings[1].sds_settings_t.sfp.pin_los = GPIO_NA,
	.sds_settings[1].sds_settings_t.sfp.pin_tx_disable = GPIO_EXP(5),
	.sds_settings[1].sds_settings_t.sfp.i2c = I2CBUS(GPIO47_I2C_SDA0, GPIO46_I2C_SCL0),
	.sds_settings[1].sds_settings_t.sfp.tx_disable_until_ready = true,
	.reset_pin = GPIO_NA,
	.port_led_set = {[MAC_SDS1] = 1},
	.led_sets = {
		{0, LEDS_2G5 | LEDS_LINK | LEDS_ACT,
		 LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT, 0},
		{0, LEDS_10G | LEDS_LINK | LEDS_ACT,
		 LEDS_2G5 | LEDS_1G | LEDS_LINK | LEDS_ACT, 0},
	},
	.led_mux_custom = 1,
	.led_mux = {0x3f, 0x11, 0x12, 0x3f, 0x15, 0x16, 0x19, 0x1a,
		    0x1d, 0x3f, 0x1e, 0x0d, 0x3f, 0x0e, 0x21, 0x3f,
		    0x22, 0x3f, 0x3f, 0x3f, 0x3f, 0x3f, 0x3f, 0x3f,
		    0x3f, 0x3f, 0x3f, 0x3f},
};

MACHINE_CUSTOM_INIT(
	// Stock firmware uses active-low LED outputs on pads 0–19.
	reg_read_m(RTL837X_REG_LED_GLB_ACTIVE);
	sfr_mask_data(0, 0xff, 0);
	sfr_mask_data(1, 0xff, 0);
	sfr_mask_data(2, 0x0f, 0);
	reg_write_m(RTL837X_REG_LED_GLB_ACTIVE);

	reg_read_m(RTL837X_REG_LED_GLB_IO_EN);
	sfr_mask_data(0, 0xff, 0xff);
	sfr_mask_data(1, 0xff, 0xff);
	sfr_mask_data(2, 0x0f, 0x0f);
	reg_write_m(RTL837X_REG_LED_GLB_IO_EN);
)
