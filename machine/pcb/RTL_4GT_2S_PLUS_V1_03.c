#define MACHINE_CHIPSET RTL8372
#include "machine_defs.h"

/* GPIO/I2C/LED settings recovered from SR-S25G2206F_NOR.bin, which the owner
 * reports working on RTL-4GT-2S+ V1.03. Front-panel order and the new image
 * still need hardware confirmation. See doc/devices/.
 */
__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	.flash_sio = 1,
	.log_to_phys_port = {NOP, NOP, NOP, 6, 1, 2, 3, 4, 5},
	.sds_settings[1].usage = SDS_SFP,
	.sds_settings[1].sds_settings_t.sfp.pin_detect = GPIO30_ACL_BIT3_EN,
	.sds_settings[1].sds_settings_t.sfp.pin_los = GPIO37,
	.sds_settings[1].sds_settings_t.sfp.pin_tx_disable = GPIO_NA,
	.sds_settings[1].sds_settings_t.sfp.i2c = I2CBUS(GPIO39_I2C_SDA4, GPIO40_I2C_SCL3_MDC1),
	.sds_settings[0].usage = SDS_SFP,
	.sds_settings[0].sds_settings_t.sfp.pin_detect = GPIO50_I2C_SCL2_UART1_TX,
	.sds_settings[0].sds_settings_t.sfp.pin_los = GPIO51_I2C_SDA2_UART1_RX,
	.sds_settings[0].sds_settings_t.sfp.pin_tx_disable = GPIO_NA,
	.sds_settings[0].sds_settings_t.sfp.i2c = I2CBUS(GPIO41_I2C_SDA3_MDIO1, GPIO40_I2C_SCL3_MDC1),
	.reset_pin = GPIO_NA,
	.high_leds = { .mux = LED_27 | LED_29, .enable = LED_29 },
	.port_led_set = {0, 0, 0, 1, 0, 0, 0, 0, 1},
	.led_sets = {
		// OEM SET0: 0x6548=0x0041017f; 0x6544[15:0]=0x0044.
		{0x000f017fUL, LEDS_2G5 | LEDS_LINK, LEDS_1G | LEDS_LINK, 0},
		// OEM SET1: 0x6540=0x0040017f; 0x653c[15:0]=0x0044.
		// 10G flag lives in 0x6528; combined extended fields are 0x001f000f.
		{0x000f017fUL, LEDS_10G | LEDS_LINK, LEDS_1G | LEDS_LINK, 0},
	},
	.led_mux_custom = 0,
	.mac_flash_offset = 0,
};

// Preserve unrelated fields; reproduce the working reference's low LED pins.
MACHINE_CUSTOM_INIT(
	reg_read_m(RTL837X_REG_LED_GLB_IO_EN);
	sfr_mask_data(0, 0xff, 0);
	sfr_mask_data(1, 0x01, 0);
	reg_write_m(RTL837X_REG_LED_GLB_IO_EN);
	reg_read_m(RTL837X_PIN_MUX_0);
	sfr_mask_data(0, 0xff, 0xff);
	sfr_mask_data(1, 0x01, 0x01);
	reg_write_m(RTL837X_PIN_MUX_0);
)
