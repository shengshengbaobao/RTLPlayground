/*
 * Realtek RTL8238B PoE controller for the KP-9000-9XHPML-X V3.1.
 * Based on RTLPlayground/firmware PR #265 and the LEDE port (067d7eb2).
 * This code is in the Public Domain.
 */

#include "8051.h"
#include "rtl837x_common.h"
#include "rtl837x_sfr.h"
#include "rtl837x_regs.h"
#include "rtl837x_flash.h"
#include "poe.h"

#pragma codeseg BANK5
#pragma constseg BANK5

#define PSE_ADDR0 0x20
#define PSE_ADDR1 0x21
#define PSE_IMAGE_SIZE 8028
#define PSE_CHUNK 12
#define BB_SCL_BIT 14
#define BB_SDA_BIT 15

extern __xdata uint8_t sfr_data[4];
extern __xdata struct flash_region_t flash_region;

__xdata struct poe_port_status poe_status;
__xdata uint8_t poe_startup_ports;
static __xdata bool poe_ready;
static __xdata uint8_t poe_addr, poe_reg, poe_len;
static __xdata uint8_t poe_data[4];
static __xdata struct {
	uint8_t bit, out, in, n;
	bool ack, ackout;
} bbs;

static void poe_bus0_setup(void)
{
	REG_SET(RTL837X_REG_I2C_MST_IF_CTRL, 0);
	REG_SET(RTL837X_REG_I2C_CTRL2, 0);
	reg_read_m(RTL837X_PIN_MUX_1);
	sfr_mask_data(0, 0x80, 0x80);
	sfr_mask_data(1, 0x07, 0x02);
	reg_write_m(RTL837X_PIN_MUX_1);
}

static bool poe_read_regs(uint8_t reg)
{
	static __xdata uint16_t tries;
	static __xdata uint8_t i;

	REG_WRITE(RTL837X_REG_I2C_CTRL, 0, (1 << (I2C_MEM_ADDR_WIDTH - 16)) | 3,
		  poe_addr >> 5, (poe_addr << 3) & 0xff);
	REG_WRITE(RTL837X_REG_I2C_IN, 0, 0, 0, reg);
	reg_bit_set(RTL837X_REG_I2C_CTRL, 0);
	for (tries = 0; tries < 2000; tries++) {
		reg_read_m(RTL837X_REG_I2C_CTRL);
		if (!(sfr_data[3] & 1)) {
			if (sfr_data[3] & 2)
				return false;
			reg_read_m(RTL837X_REG_I2C_OUT);
			for (i = 0; i < 4; i++)
				poe_data[i] = sfr_data[3 - i];
			return true;
		}
	}
	return false;
}

static void bb_scl(uint8_t hi)
{
	if (hi)
		reg_bit_set(RTL837X_REG_GPIO_32_63_OUTPUT, BB_SCL_BIT);
	else
		reg_bit_clear(RTL837X_REG_GPIO_32_63_OUTPUT, BB_SCL_BIT);
}

static void bb_sda(uint8_t hi)
{
	// Push-pull drive of both levels (in GPIO mode the pad pull-up may be off and there
	// may be no strong external pull-up). SDA is released to input only for the ACK/read bit.
	if (hi)
		reg_bit_set(RTL837X_REG_GPIO_32_63_OUTPUT, BB_SDA_BIT);
	else
		reg_bit_clear(RTL837X_REG_GPIO_32_63_OUTPUT, BB_SDA_BIT);
}

static uint8_t bb_sda_read(void)
{
	reg_read_m(RTL837X_REG_GPIO_32_63_INPUT);
	return (sfr_data[2] & 0x80) ? 1 : 0;	// GPIO47 = bit 15 = sfr_data[2] bit7
}

/* Route GPIO46/47 to plain GPIO; both lines push-pull, idle-high. */
static void bb_setup(void)
{
	reg_read_m(RTL837X_PIN_MUX_1);
	sfr_mask_data(0, 0x80, 0x00);	// SCL bus0 function bits -> 0b00 = GPIO
	sfr_mask_data(1, 0x01, 0x00);
	sfr_mask_data(1, 0x06, 0x00);	// SDA bus0 function bits -> 0b00 = GPIO
	reg_write_m(RTL837X_PIN_MUX_1);

	reg_bit_set(RTL837X_REG_GPIO_32_63_OUTPUT, BB_SDA_BIT);		// SDA idle high
	reg_bit_set(RTL837X_REG_GPIO_32_63_OUTPUT, BB_SCL_BIT);		// SCL idle high
	reg_bit_set(RTL837X_REG_GPIO_32_63_DIRECTION, BB_SDA_BIT);	// SDA output
	reg_bit_set(RTL837X_REG_GPIO_32_63_DIRECTION, BB_SCL_BIT);	// SCL output
}

static void bb_start(void)
{
	bb_sda(1);
	bb_scl(1);
	bb_sda(0);		// SDA falls while SCL high = START
	bb_scl(0);
}

static void bb_stop(void)
{
	bb_sda(0);
	bb_scl(1);
	bb_sda(1);		// SDA rises while SCL high = STOP
}

/* Clock out a byte MSB-first, then sample SDA during the ACK clock. */
static bool bb_write_byte(uint8_t value)
{
	bbs.out = value;
	for (bbs.bit = 0; bbs.bit < 8; bbs.bit++) {
		bb_sda(bbs.out & 0x80);
		bb_scl(1);
		bb_scl(0);
		bbs.out <<= 1;
	}
	// 9th clock = ACK: release SDA to input so the target can pull it low.
	bb_sda(1);							// drive latch high, then release
	reg_bit_clear(RTL837X_REG_GPIO_32_63_DIRECTION, BB_SDA_BIT);	// INPUT to sample the ACK
	bb_scl(1);
	bbs.ack = !bb_sda_read();
	bb_scl(0);
	reg_bit_set(RTL837X_REG_GPIO_32_63_DIRECTION, BB_SDA_BIT);	// resume push-pull drive
	return bbs.ack;
}

/* Read one byte MSB-first into bbs.in; master drives ACK if bbs.ackout else NACK. */
static void bb_read_byte(void)
{
	reg_bit_clear(RTL837X_REG_GPIO_32_63_DIRECTION, BB_SDA_BIT);	// release SDA (input)
	bbs.in = 0;
	for (bbs.bit = 0; bbs.bit < 8; bbs.bit++) {
		bb_scl(1);
		bbs.in <<= 1;
		if (bb_sda_read())
			bbs.in |= 1;
		bb_scl(0);
	}
	// master ACK/NACK on the 9th clock
	bb_sda(bbs.ackout ? 0 : 1);
	reg_bit_set(RTL837X_REG_GPIO_32_63_DIRECTION, BB_SDA_BIT);	// resume push-pull drive
	bb_scl(1);
	bb_scl(0);
}

/* Repeated START for reads. Every address, register and data write must ACK. */
static bool bb_transfer(bool read)
{
	bb_start();
	if (!bb_write_byte(poe_addr << 1) || !bb_write_byte(poe_reg))
		goto failed;
	if (read) {
		bb_start();
		if (!bb_write_byte((poe_addr << 1) | 1))
			goto failed;
		for (bbs.n = 0; bbs.n < poe_len; bbs.n++) {
			bbs.ackout = bbs.n + 1 < poe_len;
			bb_read_byte();
			poe_data[bbs.n] = bbs.in;
		}
	} else {
		for (bbs.n = 0; bbs.n < poe_len; bbs.n++)
			if (!bb_write_byte(poe_data[bbs.n]))
				goto failed;
	}
	bb_stop();
	return true;

failed:
	bb_stop();
	return false;
}

static uint8_t poe_channel(uint8_t port)
{
	poe_addr = port < 4 ? PSE_ADDR0 : PSE_ADDR1;
	return port < 4 ? 3 - port : port - 4;
}

static bool poe_apply_mode(uint8_t port, __xdata bool enabled)
{
	static __xdata uint8_t channel, mode_mask, previous;
	channel = poe_channel(port);
	mode_mask = 3 << (2 * channel);
	poe_len = 4;
	poe_reg = 0x10;
	if (!bb_transfer(true))
		return false;
	previous = poe_data[2];
	poe_data[2] = enabled ? poe_data[2] | mode_mask : poe_data[2] & ~mode_mask;
	if (!bb_transfer(false))
		return false;
	poe_reg = 0x14;
	if (bb_transfer(true)) {
		mode_mask = 1 << channel;
		poe_data[0] = enabled ? poe_data[0] | mode_mask : poe_data[0] & ~mode_mask;
		if (bb_transfer(false))
			return true;
	}

	/* Restore the original mode if the enable field could not be set. */
	poe_reg = 0x10;
	if (bb_transfer(true)) {
		poe_data[2] = previous;
		bb_transfer(false);
	}
	return false;
}

bool poe_get_port(uint8_t port) __banked
{
	static __xdata uint8_t channel;

	if (!poe_ready || port >= POE_PORT_COUNT)
		return false;

	channel = poe_channel(port);
	poe_bus0_setup();
	if (!poe_read_regs(0x10))
		return false;
	poe_status.admin = ((poe_data[2] >> (2 * channel)) & 3) == 3;
	poe_status.on = (poe_data[0] & (0x10 << channel)) != 0;
	if (!poe_read_regs(0x14))
		return false;
	poe_status.admin = poe_status.admin && (poe_data[0] & (1 << channel));
	if (!poe_read_regs(0x30 + (channel << 2)))
		return false;
	poe_status.volts = poe_data[3] >> 1;
	poe_status.milliamps = ((uint32_t)(((uint16_t)poe_data[1] << 8) | poe_data[0]) * 125) >> 12;
	if (!poe_read_regs(0x0c))
		return false;
	poe_status.class_id = poe_data[channel] >> 4;
	poe_status.on = poe_status.on && poe_status.milliamps;
	if (!poe_status.on)
		poe_status.class_id = 0xff;
	else if (poe_status.class_id == 0x0c)
		poe_status.class_id = 0;
	else if (poe_status.class_id < 1 || poe_status.class_id > 8)
		poe_status.class_id = 0xff;
	return true;
}

bool poe_set_port(uint8_t port, __xdata bool enabled) __banked
{
	if (!poe_ready || port >= POE_PORT_COUNT)
		return false;
	bb_setup();
	if (!poe_apply_mode(port, enabled)) {
		poe_bus0_setup();
		return false;
	}
	return poe_get_port(port) && poe_status.admin == enabled;
}

static bool poe_arm(void)
{
	poe_reg = 0xec;
	poe_len = 4;
	poe_data[0] = 3;
	poe_data[1] = poe_data[2] = poe_data[3] = 0;
	if (!bb_transfer(false))
		return false;
	poe_len = 1;
	return bb_transfer(true);
}

static bool poe_stream_image(void)
{
	static __xdata uint8_t data[PSE_CHUNK];
	static __xdata uint16_t offset;
	static __xdata uint8_t i;

	bb_start();
	if (!bb_write_byte(PSE_ADDR0 << 1) || !bb_write_byte(0xf4))
		goto failed;

	for (offset = 0; offset < PSE_IMAGE_SIZE; offset += PSE_CHUNK) {
		flash_region.addr = PSE_IMG_ADDR + offset;
		flash_region.len = PSE_CHUNK;
		flash_read_bulk(data);
		for (i = 0; i < PSE_CHUNK; i++)
			if (!bb_write_byte(data[i]))
				goto failed;
	}
	bb_stop();
	return true;

failed:
	bb_stop();
	return false;
}

static bool poe_download(void)
{
	static __xdata uint16_t i;
	__bit interrupts_enabled = EA;
	__bit sent = false;

	EA = 0;
	poe_addr = PSE_ADDR0;
	if (!poe_arm())
		goto done;
	if (!(poe_data[0] & 4)) {
		poe_reg = 0x18;
		poe_len = 4;
		poe_data[0] = poe_data[1] = 0;
		poe_data[2] = 0x20;
		poe_data[3] = 0x39;
		if (!bb_transfer(false))
			goto done;
		for (i = 0; i < 1000; i++)
			reg_read_m(RTL837X_REG_GPIO_32_63_INPUT);
		if (!poe_arm())
			goto done;
	}

	sent = poe_stream_image();
done:
	EA = interrupts_enabled;
	if (!sent)
		return false;

	/* Give the controller up to one second to verify the image. */
	poe_reg = 0xec;
	poe_len = 4;
	for (i = 0; i < 25; i++) {
		delay(8);
		EA = 0;
		sent = bb_transfer(true);
		EA = interrupts_enabled;
		if (sent && (poe_data[0] & 0x20))
			return true;
	}
	return false;
}

void poe_bringup(void) __banked
{
	static __xdata uint8_t port;

	poe_ready = false;
	flash_region.addr = PSE_IMG_ADDR;
	flash_region.len = 4;
	flash_read_bulk(poe_data);
	if (poe_data[2] != 0x39 || poe_data[3] != 0x82)
		goto unavailable;

	bb_setup();
	/* Release SDA while clocking out a transaction left over from a warm boot. */
	reg_bit_clear(RTL837X_REG_GPIO_32_63_DIRECTION, BB_SDA_BIT);
	for (port = 0; port < 9; port++) {
		bb_scl(1);
		bb_scl(0);
	}
	reg_bit_set(RTL837X_REG_GPIO_32_63_DIRECTION, BB_SDA_BIT);
	bb_stop();

	poe_reg = 0x10;
	poe_len = 4;
	poe_addr = PSE_ADDR1;
	if (!bb_transfer(true))
		goto unavailable;

	poe_addr = PSE_ADDR0;
	poe_reg = 0x1a;
	poe_len = 1;
	poe_data[0] = 0x20;
	if (!bb_transfer(false))
		goto unavailable;
	delay(100);

	poe_reg = 0x10;
	poe_len = 4;
	poe_data[0] = poe_data[1] = poe_data[2] = poe_data[3] = 0;
	if (!bb_transfer(false))
		goto unavailable;
	poe_addr = PSE_ADDR1;
	if (!bb_transfer(false))
		goto unavailable;

	for (port = 0; port < POE_PORT_COUNT; port++)
		if (!poe_apply_mode(port, false))
			goto unavailable;
	if (!poe_download())
		goto unavailable;

	delay(100);
	for (port = 0; port < POE_PORT_COUNT; port++) {
		if (!poe_apply_mode(port, (poe_startup_ports >> port) & 1)) {
			do {
				poe_apply_mode(port, false);
			} while (port--);
			goto unavailable;
		}
	}
	delay(100);
	poe_bus0_setup();
	delay(40);
	poe_ready = true;
	print_string("PoE: ready\n");
	return;

unavailable:
	poe_bus0_setup();
	print_string("PoE: controller unavailable\n");
}
