"""Audition eight original oscillator tables with identical timing and gain."""
import struct
import subprocess

import decode
from elf_reader import require

NAMES = ("sawtooth", "triangle", "sine", "square", "white-noise", "D_8012EA90",
         "eighth-pulse", "quarter-pulse")
RATE = 32000


def tone(table):
    # Two frames per table sample, with linear interpolation. 32 kHz / 128 = 250 Hz.
    frames = RATE * 5 // 4
    out = bytearray()
    for i in range(frames):
        j = i // 2 % 64
        value = table[j] if i % 2 == 0 else (table[j] + table[(j+1) % 64]) / 2
        fade = min(1, i / 320, (frames - 1 - i) / 960)
        out.extend(struct.pack(">h", round(value * 0.22 * fade)))
    return bytes(out)


def main():
    raw = subprocess.check_output([decode.BUILD / "test_waves"], text=True)
    tables = [tuple(map(int, row.split())) for row in raw.splitlines()]
    require(len(tables) == len(set(tables)) == 8 and
            all(len(t) == 64 and any(t) for t in tables), "Unexpected oscillator data")
    folder = decode.BUILD / "rendered" / "synth"
    folder.mkdir(parents=True, exist_ok=True)
    takes = []
    for i, (name, table) in enumerate(zip(NAMES, tables), 1):
        pcm = tone(table)
        require(pcm[1280:1536] == pcm[1536:1792] and any(pcm), "Period mismatch")
        decode.write_wav(folder / f"{i:02}-{name}.wav", RATE, pcm)
        takes.append(pcm)
    decode.write_wav(folder / "00-all-waves.wav", RATE, bytes(RATE // 2).join(takes))
    print("[PASS] Eight distinct tables at 250 Hz cycle rate", folder)


if __name__ == "__main__":
    main()
