#!/usr/bin/env python3
"""Derive the contiguous user MAC range from the selected PCB initializer."""

import re
import sys
from pathlib import Path


def port_map(source):
    source = re.sub(r'/\*.*?\*/|//[^\n]*', '', source, flags=re.S)
    maps = re.findall(r'\.log_to_phys_port\s*=\s*\{([^{}]+)\}', source)
    if len(maps) != 1:
        raise ValueError("expected one log_to_phys_port initializer")
    cells = [v.strip() for v in maps[0].rstrip().rstrip(',').split(',')]
    if len(cells) != 9 or any(not re.fullmatch(r'NOP|[1-9]', v) for v in cells):
        raise ValueError("expected nine literal panel numbers or NOP")
    active = [i for i, v in enumerate(cells) if v != 'NOP']
    if not active or sorted(int(cells[i]) for i in active) != list(range(1, len(active) + 1)):
        raise ValueError("panel numbers must be a permutation of 1..N")
    return {i: int(cells[i]) for i in active}


def port_range(source, chipset):
    active = list(port_map(source))
    first, last = active[0], active[-1]
    if chipset not in ('RTL8372', 'RTL8373') or (chipset == 'RTL8372' and first < 3):
        raise ValueError("invalid MAC range for chipset")
    # Firmware loops use inclusive bounds. Never silently expose an internal gap.
    if len(active) != last - first + 1:
        raise ValueError("non-contiguous MACs require a sparse port iterator")
    return first, last


if __name__ == '__main__':
    pcb = Path(sys.argv[1])
    try:
        low, high = port_range(pcb.read_text(), sys.argv[2])
    except (OSError, ValueError) as exc:
        sys.exit(f"{pcb}: {exc}")
    print(f"-DMACHINE_MIN_PORT={low} -DMACHINE_MAX_PORT={high}")
