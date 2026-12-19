# FG-4GT-2SX_V2.0

Following is documentation for unmanaged switch marked as `FG-4GT-2SX_V2.0`.

Original software is running UART on 9600 baud rate.

## Brands

* Ruiying RY-4GT-2SX

<img src="photos/FG-4GT-2SX_V2.0/RY-4GT-2SX_label.jpg" width="300" />

## What works

- All four 2.5GBASE-T RJ45 ports at 10/100/1000/2500 Mbps  
- Both SFP ports supporting 1G, 2.5G and 10G modules 
- LEDs

## Hardware notes

- The right SFP cage is physical port 6 on SerDes 0, the left cage is physical
  port 5 on SerDes 1.
- The 8B/10B receive pair of SerDes 0 is inverted on this PCB, so the board init
  hook sets the SDS 0 receive polarity bit (`sds 0` page `0x00` register `0x00`
  bit 9). Without it a 1G or 2.5G module in the right cage links and reports
  `SIG_OK`/`SYNC_OK`, but the MAC receives nothing at all. 10G modules use the
  64B/66B polarity bit instead and are not affected.
- The LEDE contributor verified the right cage with a 1G GPON stick (1000BASE-X, links at 1000M)
  and a 2.5G GPON stick (2500BASE-X, links at 2.5G): both pass traffic, and
  clearing the bit at runtime stops the receive side of both.

## PCB overview

**Board markings**  

- Top silkscreen: FG-4GT-2SX_V2.0

Front panel

<img src="photos/FG-4GT-2SX_V2.0/chassis-front.jpg" width="300" />

Top side

<img src="photos/FG-4GT-2SX_V2.0/PCB-top.jpg" width="300" />

Bottom

<img src="photos/FG-4GT-2SX_V2.0/PCB-bottom.jpg" width="300" />

## Power supply

Input power is delivered via barell plug, `12V 1A` adapter was provided.

The build selects the RTL8372 family. Build Ruiying RY-4GT-2SX with `make MACHINE=RUIYING_RY_4GT_2SX`.
