# OEM GRJ-4GT-2SX

The `OEM_GRJ_4GT_2SX` profile describes a 4 × 2.5G RJ45 and 2 × SFP+ layout.
The board definition is `machine/pcb/GRJ_4GT_2SX.c`.

The profile selects RTL8372, single-I/O Flash reads, GPIO37 and GPIO38 for
module detection, and no reset button input. Its LED masks and pad settings
follow values recovered from the supplied factory image.

The profile has been build-checked. Its panel port order, SFP detection, LED
colors and physical wiring still need hardware verification. See the
[build profile notes](../adapted_targets.md).

Build OEM GRJ-4GT-2SX with `make MACHINE=OEM_GRJ_4GT_2SX`.
