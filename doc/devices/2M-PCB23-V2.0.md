# keepLINK KP-9000-9XH-X (2M-PCB23-V2.0)

The `KEEPLINK_KP_9000_9XH_X` target selects the `2M_PCB23_V2_0` board
definition. It describes an RTL8373 with an external RTL8224 and an SFP port
on SDS1. The SFP definition uses GPIO30 for presence, GPIO37 for LOS and
GPIO39/40 for I²C. A reset input is not assigned.

These settings describe the firmware profile. A separate hardware test record
for this exact target was not identified in this audit. Confirm the PCB
silkscreen, port order, external PHY behavior and SFP signals on the unit.

Build keepLINK KP-9000-9XH-X with `make MACHINE=KEEPLINK_KP_9000_9XH_X`.
