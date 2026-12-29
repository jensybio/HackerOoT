"""Measure delivery to the consumer, independent of any audio device."""
from pathlib import Path
import statistics
import sys
import time

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import decode
from elf_reader import require
import playback
import run_task
import sfx_scan

CASES = (
    ("Cursor", 0x4809, {}),
    ("Hello", 0x6880, {"mix": "dry"}),
    ("Dead Hand", 0x3900, {"echo": 96}),
    ("Fever Dream", 0x6880, {"spec": 4, "echo": 96}),
    ("Half-rate wet", 0x6880, {"spec": 7, "echo": 48, "mix": "wet"}),
    ("Silent wet", 0x6880, {"spec": 11, "echo": 48, "mix": "wet"}),
    ("Wind Trap", 0x2857, {"spec": 16, "stop": 1.5, "echo": 96}),
    ("Automatic stop", 0x2857, {"mix": "dry"}),
)


def measure(engine, ident, args, expected):
    start = time.perf_counter()
    first = None
    data = bytearray()
    with engine.stream(ident, **args) as stream:
        for block in stream:
            require(len(block) == stream.frames * 4, "Incomplete stereo task")
            if first is None and any(block):
                first = 1000 * (time.perf_counter() - start)
            data.extend(block)
        total = 1000 * (time.perf_counter() - start)
    require(data == expected, f"{ident:#06x} PCM differs from reference")
    return first, total, stream.launches


def main():
    engine = playback.Engine()
    reference = run_task.prepare_runner("seq0")
    for name, ident, args in CASES:
        settings = {"mix": "full", **args}
        pcm = sfx_scan.playback(reference, ident, **settings)[0]
        expected = decode.little_endian(pcm)
        cold = measure(engine, ident, settings, expected)
        warm = [measure(engine, ident, settings, expected) for _ in range(3)]
        require(all(row[2] == 1 for row in warm), "Prepared assets not reused")
        first = "silent" if cold[0] is None else f"{cold[0]:.1f}/{statistics.median(r[0] for r in warm):.1f} ms"
        total = statistics.median(r[1] for r in warm)
        rate = playback.specs.timing(args.get("spec", 0))[0]
        print(f"[PASS] {name} | first signal cold/warm {first} | warm total {total:.1f} ms"
              f" | {len(pcm)*250/rate/total:.1f}x real time | starts {cold[2]}/1", flush=True)

    with engine.stream(0x6880, spec=4, echo=96) as stream:
        blocks = iter(stream)
        next(blocks)
        worker = stream._proc
        require(worker is not None and worker.poll() is None, "Delivery waited for completion")
        stream.cancel()
        require(worker.poll() is not None and not list(blocks), "Worker did not stop")
    with engine.stream(0x6880) as pending:
        pending.cancel()
        require(not list(pending) and not pending.launches, "Cancelled request started")
    print("[PASS] Early delivery, cancellation and cleanup")


if __name__ == "__main__":
    main()
