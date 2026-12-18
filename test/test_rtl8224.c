/* Run the CM754 board definition and PHY startup against mock registers. */
#include <stdio.h>
#include "rtl837x_common.h"
#include "rtl837x_sfr.h"
#include "rtl837x_regs.h"
#include "rtl837x_phy.h"
#include "rtl837x_pins.h"
#include "rtl837x_init.h"
#include "rtl837x_port.h"
#include "timer.h"
#include "hw_mock.h"
#include "support.h"

extern unsigned int alarm(unsigned int);
extern const struct machine machine;
int tests_run, tests_failed;
volatile uint32_t ticks;
struct timer rtl8224_release;
struct machine_runtime machine_detected;
const uint16_t bit_mask[16] = { 1 };
static unsigned qxgmii, sds1, eee, phy_mask, mmd_reads;
static bool pulse_low, fail_config, fail_enable, sds0_off;

void print_string(const char *s) {}
void print_byte(uint8_t b) {}
void print_short(uint16_t s) {}
void write_char(char c) {}
void print_phy_data(void) {}
void delay(uint16_t t)
{
	if (!ticks && t == 4) {
		pulse_low = (hw_reg_get(RTL837X_REG_GPIO_32_63_DIRECTION) & 16) &&
			!(hw_reg_get(RTL837X_REG_GPIO_32_63_OUTPUT) & 16);
	}
	ticks += t;
}

void phy_read(uint8_t p, uint8_t d, uint16_t r)
{
	mmd_reads++;
	SFR_DATA_U16 = 0;
}
void phy_write(uint8_t p, uint8_t d, uint16_t r, uint16_t v) {}
void phy_write_mask(uint16_t m, uint8_t d, uint16_t r, uint16_t v)
{
	if (r == 0xa610)
		phy_mask |= m;
}
void phy_modify(uint8_t p, uint8_t d, uint16_t r, uint16_t m, uint16_t v) {}
void sds_modify(uint8_t s, uint8_t p, uint8_t r, uint16_t m, uint16_t v)
{
	/* Fail the next SMI access after the switch has configured its lanes. */
	if (fail_config)
		SFR_EXEC_STATUS = 1;
}
void sds_pcs_config(uint8_t s, enum sds_modes mode, bool inband)
{
	if (!s && mode == SDS_10G_QXGMII) {
		qxgmii++;
		if (fail_enable)
			SFR_EXEC_STATUS = 1;
	}
	if (!s && mode == SDS_OFF)
		sds0_off = true;
	if (s == 1)
		sds1++;
}
void port_eee_enable(uint8_t port, uint8_t speed) { eee |= 1u << port; }

static void start(bool is_n, uint16_t id, bool config_stuck, bool smi_stuck)
{
	hw_reset();
	ticks = 0;
	pulse_low = false;
	sds0_off = false;
	fail_config = config_stuck;
	qxgmii = sds1 = eee = phy_mask = mmd_reads = 0;
	machine_detected.isRTL8373 = true;
	machine_detected.isN = is_n;
	hw_reg_set(RTL837X_REG_SMI_PORT_POLLING, 0xff);
	hw_reg_set(RTL837X_REG_GPIO_32_63_OUTPUT, 0x90);
	hardware_reset_external_phys();
#ifdef RTLP_CM754_A1
	CHECK(!pulse_low && ticks == 0 && hw_reg_get(RTL837X_REG_GPIO_32_63_OUTPUT) == 0x90,
	      "A1 leaves the unknown PHY reset pin untouched");
#else
	CHECK(pulse_low && ticks == 4 && hw_reg_get(RTL837X_REG_GPIO_32_63_OUTPUT) == 0x90,
	      "A2 drives GPIO36 low for four ticks then releases it");
#endif
	SFR_EXEC_STATUS = smi_stuck;
	SFR_DATA_U16 = id;
	/* Advance to the deadline so missing or wrong IDs fail deterministically. */
	ticks += RTL8224_RELEASE_TICKS;
	rtl837x_init();
}

static void check_fallback(void)
{
	CHECK((fail_enable ? qxgmii == 1 && sds0_off : !qxgmii) && sds1 == 1,
	      "failed quad stays off while SDS1 is initialized");
	CHECK(eee == 0xf0 && phy_mask == 0xf0, "only internal PHYs receive startup writes");
	CHECK(hw_reg_get(RTL837X_REG_SMI_PORT_POLLING) == 0xf0 &&
	      (hw_reg_get(SMI_GLB_CTRL) & 0x1ff000) == 0x1f0000, "internal ports and SFP retain polling");
}

int main(void)
{
	alarm(10);
#ifdef RTLP_CM754_A1
	hw_reset();
	hw_reg_set(RTL837X_REG_LED_GLB_ACTIVE, 0xffffffff);
	machine_custom_init();
	CHECK(hw_reg_get(RTL837X_REG_LED_GLB_ACTIVE) == 0xffffffff,
	      "A1 does not apply the A2 LED polarity override");
	CHECK(machine.mac_flash_offset == 0 && machine.reset_pin == GPIO_NA,
	      "A1 uses a generated MAC and has no configured reset pin");
	CHECK(machine.sds_settings[0].sds_settings_t.ephy.reset_pin == GPIO_NA,
	      "A1 does not assume the A2 PHY reset pin");
#else
	hw_reset();
	hw_reg_set(RTL837X_REG_LED_GLB_ACTIVE, 0xffffffff);
	machine_custom_init();
	CHECK(hw_reg_get(RTL837X_REG_LED_GLB_ACTIVE) == 0xfcdb6880,
	      "CM754 clears only the two LED polarity bits per RJ45 port");
	hw_reg_set(RTL837X_REG_LED_GLB_ACTIVE, 0);
	machine_custom_init();
	CHECK(hw_reg_get(RTL837X_REG_LED_GLB_ACTIVE) == 0,
	      "CM754 preserves inactive bits on the other LED pads");
	CHECK(machine.mac_flash_offset == 0 && machine.reset_pin == GPIO48_I2C_SCL1,
	      "CM754 uses the generated MAC and a separate GPIO48 reset button");
#endif
	CHECK(RTL8224_SDS_CMD(0, 6, 2) == 0xc10c, "N-series PCS polarity command");
	/* Switch register writes reuse the data SFRs. Inject a busy PCS at PHY entry. */
	machine_detected.isN = true;
	SFR_DATA_8 = 0x80;
	CHECK(!phy_config_8224() && SFR_SMI_REG_U16 == RTL837X_SDS_INDACS_CMD,
	      "a busy N-series PCS stops configuration before the mode write");
	SFR_DATA_8 = 0;
	start(true, 0xffff, false, false);
	CHECK(!mmd_reads, "no global PHY setup before a valid chip ID");
	check_fallback();
	start(true, 0x8221, false, false);
	check_fallback();
	start(true, 0x8224, false, true);
	check_fallback();
	start(true, 0x8224, true, false);
	CHECK(mmd_reads == 2, "a valid chip ID allows initial PHY configuration");
	CHECK(SFR_SMI_REG_U16 == RTL837X_SDS_INDACS_CMD, "check the PCS before setting QXGMII mode");
	check_fallback();
	fail_enable = true;
	start(true, 0x8224, false, false);
	check_fallback();
	fail_enable = false;
	start(true, 0x8224, false, false);
	CHECK(qxgmii == 1 && !sds0_off && sds1 == 1 && eee == 0xff && phy_mask == 0xff,
	      "a ready RTL8224 enables QXGMII and all eight copper ports");
	CHECK((hw_reg_get(SMI_GLB_CTRL) & 0x1ff000) == 0x1ff000, "normal polling covers nine ports");
	start(false, 0x8224, false, false);
	CHECK(qxgmii == 1 && eee == 0xff && phy_mask == 0xff,
	      "an RTL8373 without the N-series polarity swap still starts the quad");
	printf("%d checks, %d failed\n", tests_run, tests_failed);
	return tests_failed != 0;
}
