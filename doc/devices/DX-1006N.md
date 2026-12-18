# DOTX DX-1006N

Unmanaged switch with five 2.5G RJ45 ports and one 10G SFP+ cage.
The port configuration uses the RTL8372 family. The physical PCB revision
and chip markings are pending confirmation.

```sh
make -j30 CI=1 MACHINE=DOTX_DX_1006N
```

The reference is a 512 KiB SPI Flash dump from the owner. Its OEM
initialization configures SDS0 in copper PHY mode and changes the speed
of SDS1 after reading the module EEPROM. The board definition uses
GPIO30 for MOD_ABS, GPIO37 for RX_LOS, and GPIO39/GPIO40 for I²C.
Reset and TX_DISABLE wiring are unconfirmed.

| Front panel ports | Logical MAC | Interface |
| --- | --- | --- |
| 1–4 | 4–7 | Integrated copper PHYs |
| 5 | 3 | External copper PHY on SDS0 |
| 6 | 8 | SFP+ on SDS1 |

The copper panel order is inferred from the OEM configuration and the
standard 5+1 mapping. The two LED sets, high LED mux and enable, and
LED29 active polarity follow the OEM initialization.

The target uses single-I/O SPI Fast Read and preserves the reset value
of the fast-SPI bit. It uses the standard 125 MHz CPU clock and
115200 8N1 console. The 512 KiB image fills a 512 KiB flash chip.
Installation and updates on that capacity use a programmer.

Build verification is available. Boot, the five copper ports, SFP+
link and EEPROM, LEDs, and settings persistence await hardware testing.
