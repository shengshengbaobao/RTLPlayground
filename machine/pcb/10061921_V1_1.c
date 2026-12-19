#define MACHINE_CHIPSET RTL8372
#include "machine_defs.h"

__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	.flash_sio = 1,
	.log_to_phys_port = {NOP, NOP, NOP, 5, 1, 2, 3, 4, NOP},
	// Factory pair order: swap panel ports 1 and 2.
	.mdi_cfg = MDI_CFG(MDI_SWAPPED, MDI_SWAPPED, MDI_STRAIGHT, MDI_STRAIGHT),
	// The RTL8221D on port 5 uses the existing RTL8221-family SDS0 path.
	.sds_settings[0] = EPHY_RTL8221B(PHY_ADDR_RTL8221B_DEFAULT, GPIO_NA),
	.sds_flags[0] = SDS_SKIP_SGMII_REG04,
	.sds_settings[1].usage = SDS_UNUSED,
	.reset_pin = GPIO_NA,
	.led_sets = {
		{
			// Green at 2.5G, including the RTL8221D's extended encoding.
			LEDS_10G | LEDS_TWO_PAIR_5G | LEDS_5G | LEDS_TWO_PAIR_2G5 |
			LEDS_2G5 | LEDS_LINK | LEDS_ACT,
			// Yellow at 10/100/1000M.
			LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT,
			0, 0,
		},
	},
	.led_mux_custom = 1,
	.led_mux = {
		0x3f, 0x3f, 0x3f, 0x3f, 0x3f, 0x3f, 0x0c,
		0x3f, 0x0d, 0x1c, 0x1d, 0x3f, 0x18, 0x3f,
		0x3f, 0x19, 0x3f, 0x3f, 0x14, 0x3f, 0x3f,
		0x15, 0x3f, 0x3f, 0x10, 0x11, 0x3f, 0x3f,
	},
};

MACHINE_CUSTOM_INIT(
	// Enable the port 5 green LED pad before the runtime LED snapshot.
	reg_bit_set(RTL837X_REG_LED_GLB_IO_EN, 6);
)
