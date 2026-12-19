#ifndef POE_H
#define POE_H

#include "stdbool.h"
#include "stdint.h"

#define POE_PORT_COUNT 8

struct poe_port_status {
	bool admin;
	bool on;
	uint8_t class_id;
	uint8_t volts;
	uint16_t milliamps;
};

extern __xdata struct poe_port_status poe_status;
extern __xdata uint8_t poe_startup_ports;

void poe_bringup(void) __banked;
bool poe_set_port(uint8_t port, __xdata bool enabled) __banked;
bool poe_get_port(uint8_t port) __banked;

#endif
