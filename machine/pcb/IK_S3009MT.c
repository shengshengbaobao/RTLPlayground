#define MACHINE_CHIPSET RTL8373
#include "machine_defs.h"

__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	.log_to_phys_port = { 1, 2, 3, 4, 5, 6, 7, 8, 9 },

	.sds_settings[0] = EPHY_RTL8224(GPIO36_PWM_OUT),
	.sds_settings[1].usage = SDS_SFP,
	.sds_settings[1].sds_settings_t.sfp.pin_detect = GPIO38,
	.sds_settings[1].sds_settings_t.sfp.pin_los = GPIO_NA,
	.sds_settings[1].sds_settings_t.sfp.pin_tx_disable = GPIO_NA,
	.sds_settings[1].sds_settings_t.sfp.i2c = I2CBUS( GPIO39_I2C_SDA4, GPIO40_I2C_SCL3_MDC1 ),

	.reset_pin = GPIO_NA,
	.flash_sio = 1,
	.high_leds = { .mux = LED_27 | LED_28_SYS | LED_29, .enable = LED_28_SYS | LED_29 },
	.port_led_set = { 0, 0, 0, 0, 0, 0, 0, 0, 1 },

	/* Stock startup LED registers 0x6548/44 and 0x6540/3c. */
	.led_sets = {
		{ 0x00141UL, 0, 0x00174UL, 0 },
		{ 0x00140UL, 0xf0000UL, 0x0017fUL, 0 },
	},
	.led_mux_custom = 0,
};

MACHINE_CUSTOM_INIT(
	/* Stock LED polarity and RLDP indicator control. */
	reg_bit_set(RTL837X_REG_LED_GLB_ACTIVE, 29);
	reg_read_m(RTL837X_REG_LED_RLDP_1);
	sfr_mask_data(0, 0x03, 0x03);
	reg_write_m(RTL837X_REG_LED_RLDP_1);
	REG_SET(RTL837X_REG_LED_RLDP_2, 0xffffffffUL);
	reg_read_m(RTL837X_REG_LED_RLDP_3);
	sfr_mask_data(0, 0x0f, 0x0f);
	reg_write_m(RTL837X_REG_LED_RLDP_3);
)

#pragma codeseg BANK2

// Reapply the board's RX calibration after each active SDS1 mode change.
void machine_serdes_config(uint8_t sds, enum sds_modes mode) __banked
{
	if (sds != 1 || !machine_detected.isRTL8373)
		return;
	sds_write_v(sds, 0x21, 0x00, 0x4906);
	sds_write_v(sds, 0x36, 0x05, 0x4000);
	sds_write_v(sds, 0x1f, 0x02, 0x001f);
	if (machine_detected.isN && mode == SDS_10GBASER)
		sds_modify(sds, 0x06, 0x02, 0x2000, 0x2000);
	else if (machine_detected.isN && mode == SDS_1000BASEX)
		sds_modify(sds, 0x00, 0x00, 0x0200, 0x0200);
}
