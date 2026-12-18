### PCB-SWTG118AS-V1.0-11430

## Brands

| Brand | Type | Managed | PCB | Flash | Chip RTL |
| --- | --- | --- | --- | --- | --- |
| DOTX | DX-1009N | No | PCB-SWTG118AS-V1.0-11430 | W25Q40 (512 KiB) | RTL8373 |
| OEM | ZX-SWTG018AS | No | PCB-SWTG118AS-V1.0-11430 | ZD25WD20J (256 KiB), replaced with 4 MiB in the report | RTL8373 |
| HORACO | LG-SWTG018AS / HC-ST0910G | No | PCB-SWTG118AS-V1.0-11430 | W25Q40 (512 KiB) | RTL8373 |

### Label specifications

- **Name**: DOTX DX-1009N
- **Ports**:
  - 8 × RJ45: 10/100/1000/2500 Mbps
  - 1 × SFP+: 1000 / 2500 / 10000 Mbps

### Machine target

Select the build target that matches the model label. Both use the
`PCB_SWTG118AS_V1_0_11430.c` board definition.

```text
make MACHINE=DOTX_DX_1009N CI=1
make MACHINE=OEM_ZX_SWTG018AS CI=1
```

The ZX-SWTG018AS image is 512 KiB and requires a replacement for the
factory 256 KiB flash. The reporter verified the DX-1009N image on a
ZX-SWTG018AS with a 4 MiB replacement. [Factory backup and test report](https://github.com/coolsnowwolf/RTLPlayground/issues/12)

### What works

Tested and working on the DOTX DX-1009N:

- All eight 2.5GBASE-T RJ45 ports at 10/100/1000/2500 Mbps
- The SFP+ cage with 1G, 2.5G and 10G modules
- LEDs, matching the indications of the stock firmware

Online firmware updates is unavailable on 512k flash chip.

### Device front

<img src="photos/PCB-SWTG118AS-V1.0-11430/device_front.jpg" width="800" />

### PCB overview

**Board markings**

- Top silkscreen: PCB-SWTG118AS-V1.0-11430
- Port layout: 8 × 2.5G RJ45 + 1 × SFP+

Top side

<img src="photos/PCB-SWTG118AS-V1.0-11430/pcb_top.jpg" width="800" />

Bottom

<img src="photos/PCB-SWTG118AS-V1.0-11430/pcb_bottom.jpg" width="800" />

Front photo source: [acwifi.net](https://acwifi.net/).
