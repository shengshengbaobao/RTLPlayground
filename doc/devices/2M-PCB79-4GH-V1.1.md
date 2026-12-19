# keepLINK KP-9000-4GHML

The 2M-PCB79-4GH-V1.1 has four 2.5 GbE RJ45 ports and 2 MiB of SPI flash.
The profile assigns panel ports 1–4 to RTL8372 MACs 7–4, matching the port
order reported in the issue. Each copper port uses one link and activity
LED for 10 Mb/s through 2.5 Gb/s. Pad 28 drives the system LED. The Ethernet
MAC on the device label matches the bytes at offset `0x1FC000` in the
factory dump. The serial console uses 9600 8N1. [Board photos, boot log and factory dump](https://github.com/coolsnowwolf/RTLPlayground/issues/15)

```sh
make MACHINE=KEEPLINK_KP_9000_4GHML CI=1
```

The build produces a 512 KiB image for the first `0x80000` bytes of flash.
The updated dashboard numbering, link LEDs and SYS LED await a hardware
retest.
