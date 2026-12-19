#!/usr/bin/env python3
"""Extract the verified RTL8238B program from a matching factory dump."""

import argparse
import hashlib
from pathlib import Path

SIZE = 8028
MAGIC = b"\0\0\x39\x82"
SHA256 = "401d91bd543feb573ef9ecb99644c456c6f382cecbfcc346ffe89ea4f0d5676b"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("dump", type=Path)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    try:
        dump = args.dump.read_bytes()
        offset = dump.find(MAGIC)
        while offset >= 0 and offset + SIZE <= len(dump):
            image = dump[offset:offset + SIZE]
            if hashlib.sha256(image).hexdigest() == SHA256:
                with args.output.open("xb") as output:
                    output.write(image)
                print(f"Extracted {SIZE} bytes at offset 0x{offset:x}: {args.output}")
                return
            offset = dump.find(MAGIC, offset + 1)
    except OSError as error:
        parser.exit(1, f"{error}\n")
    parser.exit(1, "The factory dump does not contain the verified RTL8238B program.\n")


if __name__ == "__main__":
    main()
