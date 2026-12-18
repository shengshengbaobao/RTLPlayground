# PCB-K0402W-V3.0

Following is documentation for a variety of unmanaged switch internally marked as `PCB-K0402W-V3.0`. They are sold under many brands.

Original software is running UART on 9600 baud rate.

Note during opening the device: there might be a hidden 5th screw on the back
of the device just above the big label, might be covered by a QC sticker.

### Brands

* FOXNEO FNS-1200 (non-PoE; different PCB from the FNS-1200P)

  On the tested FNS-1200, the front-panel selector in the **VLAN** position
  boots RTLPlayground when it is installed on that side. In the other position,
  the switch continued forwarding traffic and the RTLPlayground web UI was
  unavailable.

  <img src="photos/PCB-K0402W-V3.0/FOXNEO_FNS-1200_label.jpg" width="400" />

  <img src="photos/PCB-K0402W-V3.0/FOXNEO_FNS-1200_flash.jpg" width="400" />

* Hisource Hi-K0402WS V3.0

<img src="photos/PCB-K0402W-V3.0/HiSource_HI-K0402WS.jpg" width="300" />

* MiMC D4S2TX(P), with the reported `PCB-K0402W-V3.0` board. Its owner
  reported normal operation without specifying the firmware version or tests.

* Ztyuav Z-QWYT0402

<img src="photos/PCB-K0402W-V3.0/Ztyuav_Z-QWYT0402.jpg" width="300" />

<img src="photos/PCB-K0402W-V3.0/Ztyuav_Z-QWYT0402_label.jpg" width="300" />

* SICSOLINK SL-G0402F

<img src="photos/PCB-K0402W-V3.0/SICSOLINK SL-G0402F.jpg" width="300"/>

* YuanLey YS25-0402 <sup><sub>Note: there are [multiple revisions](PCB-K0402W-V1.0.md) of the YS25-0402. This is the newer revision that has a "Vlan" switch on the front.</sub></sup>

<img src="photos/PCB-K0402W-V3.0/YuanLey_YS25-0402.jpg" width="300"/>

### Programming

Installation requires the SPI clamp, see
[flashing the ROM directly](../flashing.md#programmer).

The documented dual-flash board has two `BY25Q16BS` chips of 16 Mbit each. Its front switch selects between the two chips.
These can be programed independently by using said switch - so it is e.g. possible to run the original and new firmware in parallel.
The switch actually controls the HOLD line of each flash chip, and toggling the switch results in a reboot.

If the programming clip keeps HOLD not connected, the flashing will commence on whatever the switch selected, regardless on which chip was clipped.

The standard image covers the first 512 KiB of Flash. Preserve the remaining
contents, including device-specific data, when programming a larger chip.
If the programmer erases the whole chip, construct its output from a complete
backup and replace the intended firmware region. Keep the original 512 KiB
image for a compatible RTLPlayground Web update.

### What works (expected from label + similar devices)

- All four 2.5GBASE-T RJ45 ports at 10/100/1000/2500 Mbps  
- Both SFP ports supporting 1G, 2.5G and 10G modules 
- LEDs

### OEM-derived LED settings

This shared PCB definition uses LED masks and pad control recovered from the
supplied MiMC OEM backup. Its startup sets `0x6548 = 0x01740141`,
`0x6540 = 0x01450140`, and the SFP extended speed field `0x6528[19:16] = 0xf`.
The same settings apply to the other models using this PCB. An earlier report
for this PCB observed 1G amber and 2.5G green with `0x6548 = 0x01410174`.
The owner reported that the MiMC device worked normally, without specifying
the firmware version or individual tests. LED colors and traffic indication
have not been independently verified for this unit.

### PCB overview

**Board markings**  
- Top silkscreen: PCB-K0402W-V3.0 / DIP-K0402WS-V3.0  

Top side

<img src="photos/PCB-K0402W-V3.0/PCB-top.jpg" width="300" />

Bottom

<img src="photos/PCB-K0402W-V3.0/PCB-bottom.jpg" width="300" />

### T2, serial console

| `J2` pin | Signal      |
| -------- | ----------- |
| 1        | 3V3         |
| 2        | RX (Input) |
| 3        | TX (Output)  |
| 4        | GND         |


## Power supply

Input power is delivered via barell plug, `12V 1A` adapter was provided.
Board has two supply rails. `0.95` and `3.3` volt.

### `0.95` Core Voltage

Voltage is made by a `Techcode TD1720` .

### `3.3` Voltage

Voltage is created by chip marked as `Techcode TD1720`.

**There seems to have been a miscalculation when choosing the inductor and the device is ~25% more efficient with an 5V power supply.**


## Reset Mod

A reset button can be easily added by soldering a push button from TP131 (near the Spi ROM) to ground via a 1KOhm resistor.

The shared PCB definition currently assigns `GPIO30_ACL_BIT3_EN` to the reset
input. Confirm the connection and button behavior on the individual board.

Photo of the mod

<img src="photos/PCB-K0402W-V3.0/Reset_mod.jpg" width="300" />

### Build targets

These profiles select the RTL8372 family.

| Product | Build command |
| --- | --- |
| FOXNEO FNS-1200 | `make MACHINE=FOXNEO_FNS_1200` |
| Hisource Hi-K0402WS V3.0 | `make MACHINE=HISOURCE_HI_K0402WS_V3_0` |
| MiMC D4S2TX(P) | `make MACHINE=MIMC_D4S2TX_P` |
