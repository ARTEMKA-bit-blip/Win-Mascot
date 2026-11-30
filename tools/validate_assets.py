#!/usr/bin/env python3
"""Validate the fixed sprite contract without Pillow or a running compositor."""
import argparse
import struct
from pathlib import Path


def validate(directory):
    expected = {f"frame_{n:03}.png" for n in range(47)}
    found = {p.name for p in directory.glob("*.png")}
    if found != expected:
        raise ValueError(f"Missing: {sorted(expected-found)}; unexpected: {sorted(found-expected)}")
    for name in sorted(expected):
        path = directory / name
        with path.open("rb") as handle:
            header = handle.read(33)
        if header[:8] != b"\x89PNG\r\n\x1a\n" or header[12:16] != b"IHDR":
            raise ValueError(f"Not a PNG: {name}")
        width, height, depth, color = struct.unpack(">IIBB", header[16:26])
        if (width, height, depth, color) != (640, 640, 8, 6):
            raise ValueError(f"{name}: expected 640x640, 8-bit RGBA PNG")
    print(f"Validated 47 transparent-capable RGBA sprites in {directory}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path)
    validate(parser.parse_args().directory)
