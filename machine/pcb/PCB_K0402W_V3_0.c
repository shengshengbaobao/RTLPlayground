#define MACHINE_CHIPSET RTL8372
#include "machine_defs.h"

__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	.log_to_phys_port = {NOP, NOP, NOP, 6, 1, 2, 3, 4, 5},
	// Right SFP port
	.sds_settings[0].usage = SDS_SFP,
	.sds_settings[0].sds_settings_t.sfp.pin_detect = GPIO37,
	.sds_settings[0].sds_settings_t.sfp.pin_los = GPIO_NA,
	.sds_settings[0].sds_settings_t.sfp.pin_tx_disable = GPIO_NA,
	.sds_settings[0].sds_settings_t.sfp.i2c = I2CBUS( GPIO41_I2C_SDA3_MDIO1, GPIO40_I2C_SCL3_MDC1 ),
	// Left SFP port
	.sds_settings[1].usage = SDS_SFP,
	.sds_settings[1].sds_settings_t.sfp.pin_detect = GPIO38,
	.sds_settings[1].sds_settings_t.sfp.pin_los = GPIO_NA,
	.sds_settings[1].sds_settings_t.sfp.pin_tx_disable = GPIO_NA,
	.sds_settings[1].sds_settings_t.sfp.i2c = I2CBUS( GPIO39_I2C_SDA4, GPIO40_I2C_SCL3_MDC1 ),
	.reset_pin = GPIO30_ACL_BIT3_EN,
    .high_leds = { .mux = LED_28_SYS | LED_29, .enable = LED_27 | LED_28_SYS | LED_29 },
    .port_led_set = {0, 0, 0, 1, 0, 0, 0, 0, 1},
	/* Stock startup values, including the SFP extended speed mask. */
	.led_sets = {
		{ 0x00141UL, 0x00174UL, 0, 0 },
		{ 0xf0140UL, 0x00145UL, 0, 0 },
	},
	.led_mux_custom = 1,
	.led_mux = {
			0x00,0x01,0x04,0x05,0x08,0x09,0x0c,0x3f,0x0d,0x10,0x11,0x0e,0x14,0x11,0x12,0x15,0x15,0x16,0x18,0x19,0x1a,0x19,0x1d,0x1e,0x1c,0x1d,0x20,0x21
	},
};

MACHINE_CUSTOM_INIT(
	/* Stock LED polarity, blink timing, and RLDP indicator control. */
	reg_bit_set(RTL837X_REG_LED_GLB_ACTIVE, 29);
	reg_read_m(RTL837X_REG_LED_MODE);
	sfr_mask_data(1, 0x1f, 0x04);
	sfr_mask_data(0, 0xe0, 0x20);
	reg_write_m(RTL837X_REG_LED_MODE);
	reg_read_m(RTL837X_REG_LED_RLDP_1);
	sfr_mask_data(0, 0x03, 0x03);
	reg_write_m(RTL837X_REG_LED_RLDP_1);
	REG_SET(RTL837X_REG_LED_RLDP_2, 0x33333000UL);
	reg_read_m(RTL837X_REG_LED_RLDP_3);
	sfr_mask_data(0, 0x0f, 0x03);
	reg_write_m(RTL837X_REG_LED_RLDP_3);
	/* Stock 0x65dc[27:0] and 0x7f8c[27:0]. */
	reg_read_m(RTL837X_REG_LED_GLB_IO_EN);
	sfr_mask_data(3, 0x0f, 0x0f);
	sfr_mask_data(2, 0xff, 0x24);
	sfr_mask_data(1, 0xff, 0x97);
	sfr_mask_data(0, 0xff, 0x40);
	reg_write_m(RTL837X_REG_LED_GLB_IO_EN);
	reg_read_m(RTL837X_PIN_MUX_0);
	sfr_mask_data(3, 0x0f, 0x00);
	sfr_mask_data(2, 0xff, 0xdb);
	sfr_mask_data(1, 0xff, 0x68);
	sfr_mask_data(0, 0xff, 0xbf);
	reg_write_m(RTL837X_PIN_MUX_0);
	// SDS0 RX PN swap for 8B/10B (1G/2.5G SFP)
	sds_read(0, 0, 0);
	sds_write_v(0, 0, 0, SFR_DATA_U16 | 0x200);
)
