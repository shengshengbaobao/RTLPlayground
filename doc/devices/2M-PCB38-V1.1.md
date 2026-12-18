# keepLINK KP-9000-6XH-X (2M-PCB38-V1.1)

The `KEEPLINK_KP_9000_6XH_X` target selects the `2M_PCB38_V1_1` board
definition. It describes four internal copper ports, an RTL8221B copper port
on SDS0 and an SFP port on SDS1. The SFP definition uses GPIO30 for presence,
GPIO37 for LOS and GPIO39/40 for I²C. A reset input is not assigned.

These settings describe the firmware profile. A separate hardware test record
for this exact target was not identified in this audit. Confirm the PCB
silkscreen, port order, SFP signals and LED behavior on the unit.

The build selects the RTL8372 family. Build keepLINK KP-9000-6XH-X with `make MACHINE=KEEPLINK_KP_9000_6XH_X`.
