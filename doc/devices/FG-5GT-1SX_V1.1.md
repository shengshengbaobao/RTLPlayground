# Ruiying RY-5GT-1SX

| Brand | Model | Managed | PCB | Flash | Chip |
|---|---|---|---|---|---|
| Ruiying | RY-5GT-1SX | No | FG-5GT-1SX_V1.1 | 4 MiB | RTL8372 family + RTL8221B |

The board photos show four grouped RJ45 ports, a separate RJ45 uplink and an
SFP+ cage. The photos identify the external PHY as RTL8221B, and the 4 MiB
factory image contains RTL8372N and RTL8221B initialization strings.
[Board photos and factory Flash backup](https://github.com/coolsnowwolf/RTLPlayground/issues/8)

```sh
make MACHINE=RUIYING_RY_5GT_1SX CI=1
```

The profile uses the common RTL8372 5+1 topology. SDS0 serves the fifth
RJ45 port via the RTL8221B, and SDS1 serves the SFP+ cage. The SFP+
module detect signal is active-low on GPIO38. The profile uses GPIO37
for LOS and GPIO39/40 for I²C. Flash reads use single I/O.

The build produces a 512 KiB SPI image for the first `0x80000` bytes of
Flash. Keep the complete factory image for recovery.

## RY-5GT-1SX-POE

The [1 MiB factory backup in issue #27](https://github.com/coolsnowwolf/RTLPlayground/issues/27)
matches the first 1 MiB of the 4 MiB backup in issue #8 byte for byte. The
remaining 3 MiB of the larger backup are erased. This target shares the existing
switch port, SFP and LED configuration for initial hardware testing.

```sh
make MACHINE=RUIYING_RY_5GT_1SX_POE CI=1
```

PoE management is pending identification of the board's PSE controller and
its wiring. Both backups contain the same PSE console strings. The RTL8238B
extractor found no matching PSE image in the issue #27 backup.
