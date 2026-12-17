# Flashing firmware

## Programmer

Use the firmware image for the PCB fitted to the switch. Similar case labels
can refer to different PCB revisions. Disconnect the switch power before
connecting a programmer, and check the Flash chip's voltage, pin 1 and package
against the programmer and clip.

Read and save a complete backup of the original Flash. Write the firmware image
at offset `0x000000`, and verify the written data. A standard image is 512 KiB.
Preserve the rest of the Flash, including any device-specific MAC address,
calibration data or other contents. If the programmer erases the whole chip,
prepare its write image from the full backup and replace only the intended
firmware region. Follow the device notes for boards with multiple Flash chips.

A 512 KiB chip can hold the firmware on supported boards. Firmware Web updates
need at least 1 MiB because the update is staged in Flash. A replacement chip
must match the board's voltage, package and supported read mode. See the
[SPI Flash notes](mods.md) and the relevant device page.

## Stock Web interface

Some managed devices support installation from the original Web interface.
Confirm that the device and original firmware support the OEM upgrade image
before using this method. The OEM upgrade image and the standard firmware image
have different formats. The programmer method above is recommended.
