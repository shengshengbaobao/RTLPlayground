# HORACO ZX-SWTG015AS

The PCB-SWTG115AS-V1.0-11639 has five 2.5 GbE copper ports and one 10 GbE
SFP+ cage. The HORACO target shares the DX-1006N boot settings and uses its own
PCB definition with the same
SDS0 RTL8221B initialization and SDS1 module detection. The reporter
tested the DX-1006N image on this PCB, and the two LED sets in the factory
dump match the DX-1006N initialization. [Board photos, factory backup and test report](https://github.com/coolsnowwolf/RTLPlayground/issues/11)

Each copper port has two single-color LEDs, a green one next to an amber one.
LED set 0 drives the green LED from `LED0` and the amber LED from `LED2`, both
with `LEDS_LINK | LEDS_ACT`, so exactly one LED is lit per speed and it blinks
with traffic: green at 2.5G, amber at 1G, 500M, 100M and 10M. `LED1` and `LED3`
are configured in the factory dump but do not drive a pad on this PCB, which is
why the 2.5G indication has to sit on `LED0`. The factory dump additionally
drove `LED0` for every speed and put 1G on `LED2`, so a 1G link lit the amber
LED beside the green one. The green LED selects all multi-gigabit encodings, so
`0x6528` keeps the OEM extended nibble `0xf` (`0x001f000f`); none of those
encodings can occur on these copper ports. This register state
(`0x6548 = 0x00000141`, `0x6544 = 0x0000017c`) was verified on hardware with
`regset`. The SFP+ LED set is unchanged. #22

The reported ZX-SWTG015AS ships with a 256 KiB ZD25WD20J. Its 512 KiB image
was tested with a 16 MiB replacement. Confirm the PCB revision and flash
capacity on the MokerLink unit before installing its image.
The SFP+ link speed shown by the switch describes the switch-to-module
link. A multi-rate copper module can independently negotiate its RJ45
link at a lower speed.

## PCB photo

![PCB top](photos/PCB-SWTG115AS-V1.0-11639/top.jpg)

### Build targets

These profiles select the RTL8372 family.

| Product | Build command |
| --- | --- |
| HORACO ZX-SWTG015AS | `make MACHINE=HORACO_ZX_SWTG015AS` |
| MokerLink 2G05110GS | `make MACHINE=MOKERLINK_2G05110GS` |
