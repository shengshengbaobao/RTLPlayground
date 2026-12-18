# Hasivo S600W-4GT-2XGT-SE

The `HASIVO_S600W_4GT_2XGT_SE` target uses the `S600W_4GT_2XGT_SE` board
definition. It describes four internal copper ports and two external RTL8261BE
PHY ports. The firmware assigns a reset input to GPIO54 and reads a candidate
MAC address at Flash offset `0x1fc000` when the address passes validation.

This description follows the repository's board configuration. A separate
hardware test record for this exact target was not identified in this audit.
Confirm the PCB, external PHY wiring, MAC storage, LEDs and button on the unit.
The `HASIVO_S600WP_4GT_2XGT_SE` target selects a separate PCB definition.

The build selects the RTL8372 family. Build Hasivo S600W-4GT-2XGT-SE with `make MACHINE=HASIVO_S600W_4GT_2XGT_SE`.
