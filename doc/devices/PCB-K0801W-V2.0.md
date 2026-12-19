# Hisource Hi-K0801WS

Following is documentation for unmanaged switch marked as `Hi-K0801WS`.

Installation requires the SPI clamp, see
[flashing the ROM directly](../flashing.md#programmer).

### Label specifications

- **Name**: 2.5G Ethernet Switch  
- **Model**: Hi-K0801WS  
- **Ports**:  
  - 8 × RJ45: 10/100/1000/2500 Mbps  
  - 1 × SFP: 1000 / 2500 / 10000 Mbps  

### What works (expected from label + similar devices)

- All eight 2.5GBASE-T RJ45 ports at 10/100/1000/2500 Mbps  
- SFP port supporting 1G, 2.5G and 10G modules 
- LEDs

### PCB overview

**Board markings**  
- Top silkscreen: PCB-K0801W-V2.0 / DIP-KO801WS-V2.0  

Top side

<img src="photos/PCB-K0801W-V2.0/PCB-top.jpg" width="300" />

Bottom

<img src="photos/PCB-K0801W-V2.0/PCB-bottom.jpg" width="300" />

## Power supply

Input power is delivered via barell plug, `12V 1A` adapter was provided.

### Build targets

These profiles select the RTL8373 family.

| Product | Build command |
| --- | --- |
| Hisource Hi-K0801WS | `make MACHINE=HISOURCE_HI_K0801WS` |
| MiMC D8S1TX | `make MACHINE=MIMC_D8S1TX` |
