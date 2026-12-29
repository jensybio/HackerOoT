"""Demand-driven playback: real PCM, release, late assets and long runs."""
from pathlib import Path
import sys
import time

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import decode
from elf_reader import require
import playback
import run_task
import sfx_scan


def collect(engine, ident, args, release_at=None):
    data = bytearray()
    with engine.stream(ident, **args, live=True) as stream:
        for index, block in enumerate(stream, 1):
            data.extend(block)
            if release_at == index:
                stream.release()
    return bytes(data), stream


def main():
    engine = playback.Engine()
    reference = run_task.prepare_runner("seq0")
    cases = (
        (0x6880, dict(spec=4, echo=96), None),
        (0x687C, dict(mix="dry"), None),
        (0x2894, dict(mix="dry"), None),  # natural > 10 s
        (0x28E5, dict(mix="dry"), 220),  # asset discovered after prolonged silence
        (0x2857, dict(mix="dry"), 500),
        (0x2825, dict(spec=4, echo=96), 300),
        (0x2857, dict(spec=16, echo=96), 200),
        (0x4809, dict(mix="dry"), None),
        (0x6880, dict(spec=11, echo=48, mix="wet"), None),
        (0x3914, dict(mix="dry"), None),
    )
    for ident, args, release_at in cases:
        args = {"mix": "full", **args}
        pcm, stream = collect(engine, ident, args, release_at)
        # Match the exact task count, including the native sub-update offset.
        stop = (release_at + 1) * stream.frames / stream.rate if release_at else None
        expected, _, sources, _, when = sfx_scan.playback(reference, ident, stop=stop, **args)
        require(pcm == decode.little_endian(expected), f"{ident:#06x} live PCM differs")
        require(list(stream.sources) == sources, "Source mismatch")
        require(stream.scheduled_stop == (when or None), "Stop mismatch")
        require(stream.diagnostic_bytes < 4096, "Unexpected live trace size")
        print(f"[PASS] {ident:#06x} spec {args.get('spec',0)}: identical live PCM "
              f"({len(pcm)/4/stream.rate:.3f}s), {stream.launches} worker(s)", flush=True)

    # Fixed duration and dynamic release use the same boundary.
    args = dict(spec=4, echo=96, mix="full")
    timed, t = collect(engine, 0x2857, dict(args, stop=4))
    reference_pcm = decode.little_endian(sfx_scan.playback(reference, 0x2857, stop=4, **args)[0])
    require(timed == reference_pcm, "Timed live differs")
    repeat, t = collect(engine, 0x2857, dict(args, stop=4))
    require(repeat == timed and t.launches == 1, "Cached source plan was not reused")
    print("[PASS] Timed live with cached assets", flush=True)

    # 65 seconds of uninterrupted synthetic time; never store the whole take.
    t0 = time.monotonic()
    ref, *_ = sfx_scan.probe(reference, 0x2857)
    prefix = decode.little_endian(ref)
    with engine.stream(0x2857, live=True, mix="dry") as stream:
        task = 0
        signal_after_60 = False
        for block in stream:
            task += 1
            if task * len(block) <= len(prefix):
                require(block == prefix[(task-1)*len(block):task*len(block)], "Long prefix mismatch")
            if task * stream.frames >= 60 * stream.rate:
                signal_after_60 |= any(block)
            if task * stream.frames >= 65 * stream.rate and not stream._release.is_set():
                stream.release()
        require(signal_after_60 and stream.scheduled_stop > 65 - .1, "Sustained signal lost")
        require(stream.diagnostic_bytes < 4096 and stream.launches == 1, "Unbounded trace or restart")
        print(f"[PASS] 65s uninterrupted Wind Trap; {stream.diagnostic_bytes} diagnostic bytes; "
              f"{time.monotonic()-t0:.1f}s wall time", flush=True)

    with engine.stream(0x2857, live=True) as stream:
        iterator = iter(stream)
        next(iterator)
        worker = stream._proc
        time.sleep(.2)
        require(worker.poll() is None, "Idle worker unexpectedly ended")
        stream.cancel()
        require(worker.poll() is not None and not list(iterator), "Cancel failed")
    print("[PASS] Idle worker, immediate cancellation and cleanup", flush=True)


if __name__ == "__main__":
    main()
