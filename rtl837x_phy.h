#ifndef _RTL837X_PHY_H_
#define _RTL837X_PHY_H_

#include "machine.h"

#define PHY_SPEED_10M	0x2
#define PHY_SPEED_100M	0x3
#define PHY_SPEED_1G	0x4
#define PHY_SPEED_2G5	0x5
#define PHY_SPEED_5G	0x6
#define PHY_SPEED_10G	0x7
#define PHY_SPEED_AUTO	0x10
#define PHY_OFF		0xff

struct phy_settings {
	uint8_t duplex;
	uint8_t port;
	uint8_t speed;
	uint8_t is10g_port;
};

/* RTL8261BE MMD 30 LED mode words, separate from the RTL8261C/D LED block. */
#define RTL8261BE_LED_10G       0x0001
#define RTL8261BE_LED_5G        0x0004
#define RTL8261BE_LED_2G5       0x0010
#define RTL8261BE_LED_1G        0x0040
#define RTL8261BE_LED_100M      0x0100
#define RTL8261BE_LED_RX_ACT    0x0004
#define RTL8261BE_LED_TX_ACT    0x0008
#define RTL8261BE_LED_LINK_EN   0x0200

struct rtl8261be_led_mode {
	uint8_t index;
	uint16_t speeds;
	uint16_t behavior;
};

struct phy_settings_rtl8261be {
	bool serdes_hso_inv; // Serdes Invert lane output
	bool serdes_hsi_inv; // Serdes Invert lane input
	bool preserve_serdes_polarity;
	uint8_t led_count;
	__code const struct rtl8261be_led_mode *led_modes;
};

extern __xdata struct phy_settings phy_settings;

#define RTL8224_RELEASE_TICKS (SYS_TICK_HZ * 5 / 2)

bool rtl8224_phy_enable(void) __banked;
void phy_config_8221b(uint8_t sds) __banked;
bool rtl8224_wait_ready(void) __banked;
bool phy_config_8224(void) __banked;
void phy_set_speed(void) __banked;
void phy_set_duplex(void) __banked;
void phy_show(uint8_t port) __banked;
void phy_reset(uint8_t port) __banked;
bool rtl8224_sds_write(uint16_t sds_cmd, __xdata uint16_t val) __banked;
void phy_config_8261(uint8_t phy) __banked;
uint8_t get_phy_max_speed(enum phy_type phytype) __banked;
void hardware_reset_external_phys(void) __banked;

#define RTL8224_SDS_CMD(sds, page, reg) \
    (0xc000u | ((uint16_t)((reg) & 0x1f) << 7) | (((page) & 0x3f) << 1) | ((sds) & 1))

#endif
