# UGREEN CM753

The CM753-35048 A1 PCB has five 2.5 GbE RJ45 ports and one 10 GbE SFP+
port. The RTL8372N handles four copper ports directly. The profile assigns
the fifth copper port to SDS0 via the RTL8221B and the SFP+ port to SDS1.
The boot-time topology, port numbering, LED routing and SFP+ module detection
await hardware validation. The profile uses MDIO address 0 for the external
PHY, GPIO38 for module presence and GPIO39/40 for I²C.
The `UGREEN_CM753` target selects `machine/pcb/UGREEN_CM753_35048_A1.c`.

The three 2 MiB SPI flash chips at U2, U8 and U9 have distinct factory
images. Preserve the dumps by PCB location. The active flash for each
position of the front-panel mode switch still needs to be confirmed before
choosing a chip to program. [Board photos and factory dumps](https://github.com/coolsnowwolf/RTLPlayground/issues/9)

```sh
make MACHINE=UGREEN_CM753 CI=1
```

The build produces a 512 KiB image for the first `0x80000` bytes of the
selected flash. The mode switch and in-system firmware updates on this
board await hardware validation.
