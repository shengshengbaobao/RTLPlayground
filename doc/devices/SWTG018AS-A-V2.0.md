# SWTG018AS-A V2.0

The Lianguo LG-SG8T1 (WEB), also identified as ZX903-SWTGW218AS, has eight
2.5 GbE RJ45 ports and one SFP+ port. The RTL8373 connects to an RTL8224 PHY
on SerDes 0 and the SFP+ cage on SerDes 1.
[Source device identification](https://github.com/DickDock/rtlplayground-swtg018as/blob/fbbc0b2eda9fac71feb25d90bf8a65bc5bd73167/README.en.md)

The RJ45 LEDs indicate 2.5 GbE links in green and 10/100/1000 Mb/s links in
yellow. The SFP+ port has a single green link/activity LED.
[Source board definition](https://github.com/DickDock/rtlplayground-swtg018as/blob/fbbc0b2eda9fac71feb25d90bf8a65bc5bd73167/machine.c#L358-L395)

Build the 512 KiB image for this model.

```sh
make MACHINE=LIANGUO_LG_SG8T1_WEB
```

Firmware build and image checks passed. Hardware testing is pending.
