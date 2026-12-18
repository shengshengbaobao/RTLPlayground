# Hisource Hi-K0501WS V1.0

The board is marked `PCB-K0501W-V1.0 DIP-K0501WS-V1.0` and has five
RJ45 jacks, an SFP cage and a 2 MiB factory flash. [Board photos and SPI backup](https://github.com/coolsnowwolf/RTLPlayground/issues/25)

The `HISOURCE_HI_K0501WS_V1_0` profile follows the V2.0 wiring. It maps
ports 1–4 to MACs 4–7, the RTL8221D on port 5 to MAC3/SDS0 and the SFP
cage to MAC8/SDS1. Port order, SFP pins and LED modes await V1.0 hardware
validation.

Keep a full factory dump before [initial SPI installation](../flashing.md#programmer).

![PCB top](photos/PCB-K0501W-V1.0/pcb-top.jpg)
![PCB bottom](photos/PCB-K0501W-V1.0/pcb-bottom.jpg)

The build selects the RTL8372 family. Build Hisource Hi-K0501WS V1.0 with `make MACHINE=HISOURCE_HI_K0501WS_V1_0`.
