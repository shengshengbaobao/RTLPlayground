#ifndef TELNETD_H
#define TELNETD_H

#include <stdint.h>

#define TELNET_PORT 23

extern __xdata uint8_t telnet_enabled;
extern __xdata uint8_t telnet_capture;
extern __xdata uint8_t telnet_drop_pending;

void telnetd_init(void) __banked;
void telnet_set_enabled(uint8_t enabled) __banked;
void telnet_drop_session(void) __banked;
void telnetd_appcall(void) __banked;
void telnet_capture_char(uint8_t c) __banked;

#endif
