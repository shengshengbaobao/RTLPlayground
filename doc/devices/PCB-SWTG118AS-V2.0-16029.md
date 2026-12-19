### PCB-SWTG118AS-V2.0-16029

## Brands
|Brand|Type|Managed|PCB|Flash|Chip RTL|
|---|---|---|---|---|---|
| MokerLink | ZX-SWTGW218AS | Yes|  PCB-SWTG118AS-V2.0-16029 | 2MB (FM25Q16A)| 8373N + 8224N |
| HORACO | HC-SWTGW218AS | Yes | PCB-SWTG118AS-V2.0-16029 | 2MB | 8373 |


The HORACO HC-SWTGW218AS is also sold with the
[PCB-SWTG018AS-A V2.0.1_19649](PCB-SWTG018AS-A-V2.0.1_19649.md) board, which needs a different firmware. Check the marking
on the PCB before flashing.

The PHY and flash-chip models for the tested HORACO units remain unverified.


## Photos

<img src="photos/PCB-SWTG118AS-V2.0-16029/front.jpg" width="800" />

<img src="photos/PCB-SWTG118AS-V2.0-16029/label.jpg" width="800" />

## PCB

See up'n'atom's Repo:

https://github.com/up-n-atom/SWTG118AS/blob/main/photos/SWTG118AS-v2.0/SWTG118AS-v2.0-pcb-top.JPG

https://github.com/up-n-atom/SWTG118AS/blob/main/photos/SWTG118AS-v2.0/SWTG118AS-v2.0-pcb-bottom.JPG

### Build targets

| Product | Build command |
| --- | --- |
| HORACO HC-SWTGW218AS V2.0 | `make MACHINE=HORACO_HC_SWTGW218AS_V2_0` |
| MokerLink ZX-SWTGW218AS | `make MACHINE=MOKERLINK_ZX_SWTGW218AS` |
