# SFP and SFP+ ports

The selected PCB definition describes each cage's SerDes, module-detect,
RX-LOS, TX-disable and I2C connections. Some signals are unavailable or
unconnected on particular boards. Check the PCB documentation and
`machine/pcb/` definition before assuming a signal is present.

## Host link rate

In Auto mode, the firmware reads the module EEPROM and chooses a SerDes mode
from the nominal bit rate in byte 12. The current mapping in `sfp.c` is:

| EEPROM byte 12 | Selected host mode |
|---|---|
| `0x01`–`0x02` | 100BASE-FX |
| `0x0c`–`0x0d` | 1000BASE-X |
| `0x19`–`0x20` | 2500BASE-X |
| `0x62` and above | 10GBASE-R |

Other values have no automatic mapping. Selecting 10G for a higher advertised
rate does not establish module compatibility. The EEPROM rate describes the
signalling rate in units of 100 Mbit/s, which includes line coding overhead.
For example, 1000BASE-X uses 8b/10b coding at 1.25 Gbaud.

Set the port rate explicitly when the module requires a different host
interface. A Huawei MA5671A that reports 1G and uses 2500BASE-X on its host
interface needs **2.5G** on the Ports page. For front-panel port 6, the
console command is `sfp 6 2g5`. Save the configuration to retain the setting
across reboots. Use `sfp 6 auto` to resume EEPROM-based selection.

## Module signals and I2C

Module detection normally uses the active-low MOD-DEF0 signal. The firmware
waits for the module to become ready and reads its EEPROM over the configured
I2C bus. See `sfp.c` and `rtl837x_pins.c` for the current implementation.
The data layout is described in the [SFF-8472 standard](https://members.snia.org/document/dl/25916).

RX-LOS is normally high when the module reports loss of signal and low when
reception is acceptable. The firmware reports these states only when the PCB
profile supplies a connected RX-LOS input. TX-disable is a separate output.
TX-fault and other signals may be unconnected or unavailable. Presence, link
status and signal readings depend on the board wiring and module, so verify
them on the actual hardware.
