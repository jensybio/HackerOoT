#!/usr/bin/env python3
"""Generate HoB's temporary RGBA32 item icons from extracted vanilla assets."""
import argparse
import re
from pathlib import Path


def read_rgba32(path, width, height):
    words = re.findall(r"0x([0-9a-fA-F]{16})\b", path.read_text())
    data = b"".join(bytes.fromhex(word) for word in words)
    if len(data) != width * height * 4:
        raise ValueError(f"{path}: expected {width}x{height} RGBA32 data, got {len(data)} bytes")
    return data


def recolor_gust(data):
    out = bytearray()
    for r, g, b, a in zip(data[0::4], data[1::4], data[2::4], data[3::4]):
        out.extend((r * 45 // 100, min(255, g * 135 // 100), b * 65 // 100, a))
    return out


def pad_medallion(data):
    out = bytearray(32 * 32 * 4)
    for y in range(24):
        start = ((y + 4) * 32 + 4) * 4
        out[start:start + 24 * 4] = data[y * 24 * 4:(y + 1) * 24 * 4]
    return out


def write_rgba32(path, data):
    if len(data) != 32 * 32 * 4:
        raise ValueError("Expected 32x32 RGBA32 output")
    words = [f"0x{data[i:i + 8].hex().upper()}," for i in range(0, len(data), 8)]
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\n".join(" ".join(words[i:i + 4]) for i in range(0, len(words), 4)) + "\n")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("kind", choices=("gust", "room-reset", "link-warp"))
    parser.add_argument("source", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    if args.kind == "gust":
        data = recolor_gust(read_rgba32(args.source, 32, 32))
    else:
        data = pad_medallion(read_rgba32(args.source, 24, 24))
    write_rgba32(args.output, data)


if __name__ == "__main__":
    main()
