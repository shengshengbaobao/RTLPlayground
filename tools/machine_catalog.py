"""Shared device naming rules and the machine target index."""

import argparse
import json
from pathlib import Path
import re

MODEL_MAX_LEN = 31
TARGETS = Path('doc/machine_targets.md')


def vendor_spellings(entries):
    """Collect the registry's spelling of each brand and reject conflicts."""
    spellings = {}
    for entry in entries:
        vendor = entry['friendly_name'].partition(' ')[0]
        spelling = spellings.setdefault(vendor.casefold(), vendor)
        if spelling != vendor:
            raise ValueError(f'inconsistent vendor spelling: {spelling} and {vendor}')
    return spellings


def machine_name(model):
    """Use one separator for each punctuation run, including parentheses."""
    return re.sub(r'[^A-Z0-9]+', '_', model.upper()).strip('_')


def pcb_name(doc_name):
    """Keep a literal plus distinct from the double underscore variant separator."""
    return re.sub(r'[^A-Za-z0-9_]', '_', doc_name.replace('+', '_PLUS'))


def validate_name(model, pcb):
    if not re.fullmatch(r'[A-Za-z0-9][A-Za-z0-9.+_-]* [A-Za-z0-9][A-Za-z0-9 .()+_-]*', model):
        raise ValueError(f'expected vendor and model, got {model!r}')
    if len(model) > MODEL_MAX_LEN:
        raise ValueError(f'{model!r} exceeds {MODEL_MAX_LEN} bytes')
    vendor = model.split()[0]
    if pcb.upper().startswith(machine_name(vendor) + '_'):
        raise ValueError(f'remove the vendor prefix from PCB {pcb}')


def target_index(entries):
    lines = [
        '# Machine targets',
        '',
        'Generated from `machine/machines.json` by `python3 tools/machine_catalog.py --write`.',
        'Use the exact `MACHINE` value for the PCB and wiring of your device.',
        'Check the [device notes](supported_devices.md) for hardware test coverage.',
        '`OEM` identifies generic profiles and units without a confirmed brand.',
        '',
        '| Machine target | Device name | PCB definition |',
        '| --- | --- | --- |',
    ]
    seen = set()
    for entry in sorted(entries, key=lambda item: item['machine']):
        name, model, pcb = (entry[key] for key in ('machine', 'friendly_name', 'pcb'))
        validate_name(model, pcb)
        if not isinstance(entry.get('separate_sys_led', False), bool):
            raise ValueError(f'{name}: separate_sys_led must be a boolean')
        if name != machine_name(model):
            raise ValueError(f'{model!r} requires MACHINE={machine_name(model)}, got {name}')
        if name in seen:
            raise ValueError(f'duplicate MACHINE={name}')
        seen.add(name)
        lines.append(f'| `{name}` | {model} | `{pcb}` |')
    vendor_spellings(entries)
    return '\n'.join(lines) + '\n'


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--write', action='store_true', help='regenerate the target index')
    args = parser.parse_args()
    try:
        index = target_index(json.loads(Path('machine/machines.json').read_text(encoding='utf-8')))
    except (ValueError, KeyError, TypeError) as exc:
        parser.error(f'machine/machines.json: {exc}')
    if args.write:
        TARGETS.write_text(index, encoding='utf-8')
    elif TARGETS.read_text(encoding='utf-8') != index:
        parser.error(f'{TARGETS} is stale, run python3 tools/machine_catalog.py --write')
