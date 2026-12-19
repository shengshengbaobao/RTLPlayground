# Modifications

## SPI-Flash Memory

SPI Flash can be replaced when the board and replacement chip are compatible.
The standard firmware image is 512 KiB. Supported boards with a 512 KiB chip
can run it, and in-system firmware updates need at least 1 MiB for staging.
When replacing a chip, consider 2 MiB or more and preserve the original device
data. Check the board's addressing and data layout before selecting a capacity.

### Size

The SoC uses 24-bit Flash addresses, covering up to 16 MiB in theory. The
[20240111 board documentation](devices/20240111.md) reports a 16 MiB chip.
This does not establish compatibility with every chip or board.

### Speed

The SOC (RTL837x network chip) is connected via an SPI-BUS to the flash memory. SPI-BUS frequency is `62.5 MHz`.
Look in the datasheet for `AC Electrical Characteristics` and lookup symbol `Fr`. Maximum value should be equal or higher than `62.5 MHz`.
A device that supports the highest possible clock speed is not a better device, nor is the SOC going to run faster. So pick one which have common frequency between `80 MHz` to `133 MHz`.
Memory speed is dictated by the SPI-BUS clock frequency which is `62.5 MHz`.

### SPI Operation

By default, SPI-BUS uses `CLK`, `CS`, `DI` and `DO`. To increase the data throughput without increasing the bus frequency, a single command can run in `DUAL SPI operation`. This means that for a specific command `DI` and `DO` are both used to transfer the data to/from the device. So it makes the data transfer up-to twice as fast. Although the SOC datasheet doesn’t mention it, our software is making use of this mode.

### Package

Most use package are `SO8`-type may also called `SOIC8`-type. Which can also have different width. Like `150-mil`, `208-mil` or `300-mil`. Best to measure what you need and confirm the measurement with the device-datasheet.

### Specification

1. Size: the image is 512 KiB. In-system firmware updates need at least 1 MiB.
2. Speed: `62.5 MHz` or better.
3. The standard read mode uses `BBh`, `Dual I/O Fast Read`. Some PCB profiles
   use single-I/O read instead. Check the selected board definition and chip.

### Known Working

This list is incomplete.

| Brand      | Partnumber |
| ---------- |----------- |
| GigaDevice | GD25Q32E   |
| Fundan     | FM25Q16A   |
| Puya       | P25D40SH   |
| Winbond    | W25Q16JV   |
| Winbond    | W25Q32FV   |
| Winbond    | W25Q32JV   |
| Winbond    | W25Q16JL   |
| Winbond    | W25Q16DV   |
| Winbond    | W25Q80DV   |
| Winbond    | W25Q16BV   |

*NOTE*: Part numbers are incomplete. Part numbers may contain additional information such as package, temperature specifications, and even the number of devices on a reel. So always check the datasheet so that you have the right orderable partnumber.
