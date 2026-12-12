#pragma codeseg BANK3
#pragma constseg BANK3

#include "8051.h"
#include "stdint.h"
#include "stdbool.h"

#include "rtl837x_sfr.h"
#include "rtl837x_regs.h"
#include "rtl837x_common.h"
#include "rtl837x_pins.h"
#include "rtl837x_phy.h"
#include "rtl837x_port.h"
#include "rtl837x_serdes.h"
#include "machine.h"
#include "phy.h"
#include "boot.h"
#include "sfp.h"
#include "timer.h"

extern __code const struct machine machine;

// SFP1 b0 = 1 => module missing, b1 = 1 => LOS;
// SFP2 b4 = 1 => module missing, b5 = 1 => LOS;

__xdata uint8_t sfp_pins_last;
__xdata char sfp_module_vendor[2][17];
__xdata char sfp_module_model[2][17];
__xdata char sfp_module_serial[2][17];
__xdata uint8_t sfp_options[2];
__xdata bool sfp_ddm_inferred[2];
__xdata uint8_t sfp_buf[16];	/* scratch for one I2C transaction, the controller reads at most 16 bytes */
__xdata uint8_t sfp_speed[2];
__xdata struct timer sfp_wake[2];
static __xdata uint8_t sfp_wake_state[2];

#define SFP_DDM_ADDRESS_CHANGE	0x04

enum sfp_wake_state {
	SFP_WAKE_IDLE,
	SFP_WAKE_MODULE,
	SFP_WAKE_DDM,
};




static inline uint8_t sfp_rate_to_sds_config(uint8_t rate)
{
	if (rate == 0x1 || rate == 0x2)
		return SDS_100FX;
	if (rate == 0xc || rate == 0xd)
		return SDS_1000BASEX;
	if (rate >= 0x19 && rate <= 0x20)  // Ethernet 2.5 GBit
		return SDS_2500BASEX;
	if (rate >= 0x62 /* && rate < 0x70 */) // Force higher rates to 10G (e.g., 25G, 50G)
		return SDS_10GBASER;

	return 0xff;
}




bool sfp_print_info(uint8_t sfp) __banked
{
	// This loops over the Vendor-name, Vendor OUI, Vendor PN and Vendor rev ASCII fields
	for (uint8_t i = 16; i < 64; i++) {
		if (!(i & 0xf) && !sfp_read_block(sfp, i, 16))
			return false;
		if (i < 20 || i >= 60 || (i >= 36 && i < 40)) // Skip Non-ASCII codes
			continue;
		uint8_t c = sfp_buf[i & 0xf];
		if (c)
			write_char(c);
	}
	print_string("\n");

	return true;
}


// Normalize strings from EEPROM by removing any trailing spaces; this allows simpler comparisons
bool sfp_read_field(__xdata char *dst, uint8_t sfp, uint8_t start, uint8_t length) __banked __reentrant
{
	if (!sfp_read_block(sfp, start, length))
		return false;

	dst[length] = NUL;
	for (uint8_t i = 0; i < length; i++) {
		uint8_t c = sfp_buf[i];
		if (c && (c < 0x20 || c > 0x7e || c == '"' || c == '\\'))
			c = '.';
		dst[i] = c;
	}

	while (length-- > 0 && (dst[length] == ' ' || dst[length] == NUL))
		dst[length] = NUL;

	return true;
}



bool sfp_get_info(uint8_t sfp) __banked
{
	if (!sfp_read_field(sfp_module_vendor[sfp], sfp, 20, 16))
		return false;
	if (!sfp_read_field(sfp_module_model[sfp], sfp, 40, 16))
		return false;

	return sfp_read_field(sfp_module_serial[sfp], sfp, 68, 16);
}



static bool sfp_probe_ddm(uint8_t sfp) __reentrant
{
	/* Verify the SFP identifier and read A2h bytes 96–111 (live diagnostics). */
	if (!sfp_read_block(sfp, 0, 1) || sfp_buf[0] != 0x03 || !sfp_read_block(sfp, 224, 16))
		return false;

	uint16_t voltage = ((uint16_t)sfp_buf[2] << 8) | sfp_buf[3];
	if ((sfp_buf[14] & 1) || voltage == 0 || voltage == 0xffff)
		return false;
	/* Without external calibration, Vcc is reported in units of 100 µV. */
	if (!(sfp_options[sfp] & SFP_DDM_EXTERNAL_CAL) && (voltage < 25000 || voltage > 45000U))
		return false;

	/* Validate the A2h voltage alarm thresholds and the SFF-8472 CC_DMI sum. */
	uint8_t checksum = 0;
	for (uint8_t offset = 0; offset < 96; offset += 16) {
		if (!sfp_read_block(sfp, 0x80 | offset, 16))
			return false;
		if (offset == 0) {
			uint16_t high = ((uint16_t)sfp_buf[8] << 8) | sfp_buf[9];
			uint16_t low = ((uint16_t)sfp_buf[10] << 8) | sfp_buf[11];
			if (high <= low)
				return false;
		}
		uint8_t length = offset == 80 ? 15 : 16;
		for (uint8_t i = 0; i < length; i++)
			checksum += sfp_buf[i];
	}
	return checksum == sfp_buf[15];
}


/* Inititalize SFP GPIOs */
void setup_sfp_gpio(void) __banked
{
	for (uint8_t sfp = 0; sfp < 2; sfp++) {
		if (machine.sds_settings[sfp].usage != SDS_SFP)
			continue;
		__code const struct sfp_port *pins = &machine.sds_settings[sfp].sds_settings_t.sfp;
		gpio_input_setup(pins->pin_detect);
		gpio_input_setup(pins->pin_los);
		gpio_output_setup(pins->pin_tx_disable, pins->tx_disable_until_ready);
	}
}

static void sfp_disable_tx(uint8_t sfp)
{
	__code const struct sfp_port *pins = &machine.sds_settings[sfp].sds_settings_t.sfp;
	if (pins->tx_disable_until_ready)
		gpio_output(pins->pin_tx_disable, true);
}



static bool sfp_module_read(uint8_t sfp)
{
	uint8_t rate;

	// Read Reg 11: Encoding, see SFF-8472 and SFF-8024
	// Read Reg 12: Signalling rate (including overhead) in 100Mbit: 0xd: 1Gbit, 0x67:10Gbit
	if (!sfp_read_block(sfp, 11, 2))
		return false;

	rate = sfp_buf[1];
	if (sfp_speed[sfp] == SFP_SPEED_100M)
		rate = 0x1;
	else if (sfp_speed[sfp] == SFP_SPEED_1G)
		rate = 0xc;
	else if (sfp_speed[sfp] == SFP_SPEED_2G5)
		rate = 0x19;
	else if (sfp_speed[sfp] == SFP_SPEED_10G)
		rate = 0x69;
	print_string("  Rate: "); print_byte(rate);  // Normally 1, but 0 for DAC, can be ignored?
	print_string("  Encoding: "); print_byte(sfp_buf[0]);
	print_string("  Module: ");
	if (!sfp_print_info(sfp))
		return false;
	print_string("\n");

	if (!sfp_read_block(sfp, 92, 1))
		return false;
	sfp_options[sfp] = sfp_buf[0];
	if (!sfp_get_info(sfp))
		return false;

	uint8_t mode = sfp_rate_to_sds_config(rate);
	if (mode == 0xff)
		return false;
	/* The MA5671A declares 1G but uses 2500BASE-X on the host side. */
	if (mode == SDS_1000BASEX && sfp_speed[sfp] == SFP_SPEED_AUTO &&
	    !strcmp(sfp_module_vendor[sfp], "HUAWEI") &&
	    !strcmp(sfp_module_model[sfp], "MA5671A"))
		mode = SDS_2500BASEX;
	sds_pcs_config(sfp, mode, true);
	__code const struct sfp_port *pins = &machine.sds_settings[sfp].sds_settings_t.sfp;
	if (pins->tx_disable_until_ready) {
		if (gpio_pin_test(pins->pin_detect)) {
			sds_pcs_config(sfp, SDS_OFF, false);
			return false;
		}
		gpio_output(pins->pin_tx_disable, false);
	}

	/* Let diagnostics settle after link setup. The fallback uses direct A2h reads only. */
	if (!(sfp_options[sfp] & (SFP_DDM_SUPPORTED | SFP_DDM_ADDRESS_CHANGE))) {
		timer_set(&sfp_wake[sfp], CLOCK_SECOND);
		sfp_wake_state[sfp] = SFP_WAKE_DDM;
	}

	return true;
}

bool sfp_ready(uint8_t sfp) __banked
{
	return !(sfp_pins_last & (1 << (sfp << 2))) && sfp_wake_state[sfp] != SFP_WAKE_MODULE;
}

void handle_sfp(void) __banked
{
	for (__xdata uint8_t sds = 0; sds < 2; sds++) {
		if (machine.sds_settings[sds].usage != SDS_SFP)
			continue;

		__xdata uint8_t port = sds == 1 ? MAC_SDS1 : MAC_SDS0;

		if (!gpio_pin_test(machine.sds_settings[sds].sds_settings_t.sfp.pin_detect)) {
			if (sfp_pins_last & (0x1 << (sds << 2))) {
				sfp_pins_last &= ~(0x01 << (sds << 2));
				sfp_options[sds] = 0;
				sfp_ddm_inferred[sds] = false;
				sfp_disable_tx(sds);
				print_string("\n<MODULE INSERTED>  port: "); print_phys_port(port); write_char('\n');
				timer_set(&sfp_wake[sds], SFP_WAKE_TICKS);
				sfp_wake_state[sds] = SFP_WAKE_MODULE;
			} else if (sfp_wake_state[sds] != SFP_WAKE_IDLE && timer_expired(&sfp_wake[sds])) {
				uint8_t wake_state = sfp_wake_state[sds];
				sfp_wake_state[sds] = SFP_WAKE_IDLE;
				if (wake_state == SFP_WAKE_DDM) {
					sfp_ddm_inferred[sds] = sfp_probe_ddm(sds);
				} else if (!sfp_module_read(sds)) {
					print_string("SFP: module setup failed, retrying on the next poll\n");
					sfp_pins_last |= 0x01 << (sds << 2);
				}
			}
		} else {
			if (!(sfp_pins_last & (0x1 << (sds << 2)))) {
				sfp_pins_last |= 0x01 << (sds << 2);
				sfp_wake_state[sds] = SFP_WAKE_IDLE;
				sfp_disable_tx(sds);
				print_string("\n<MODULE REMOVED>  port: "); print_phys_port(port); write_char('\n');
				sds_pcs_config(sds, SDS_OFF, false);
			}
		}

		if (machine.sds_settings[sds].sds_settings_t.sfp.pin_los == GPIO_NA)
			continue;
		if (!gpio_pin_test(machine.sds_settings[sds].sds_settings_t.sfp.pin_los)) {
			if (sfp_pins_last & (0x2 << (sds << 2))) { // 0x2 0x08
				sfp_pins_last &= ~(0x02 << (sds << 2));
				print_string("\n<SFP-RX OK>  port: "); print_phys_port(port); write_char('\n');
			}
		} else {
			if (!(sfp_pins_last & 0x2 << (sds << 2))) {
				sfp_pins_last |= 0x02 << (sds << 2);
				print_string("\n<SFP-RX LOS>  port: "); print_phys_port(port); write_char('\n');
			}
		}
	}
}
