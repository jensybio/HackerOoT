"""Render a centered SFX ID through the original SFX manager."""
import argparse
import math
import subprocess
import sys

import assets
import sfx_scan
import specs
import layered
import decode
from elf_reader import require
import run_task
import sequence
import sequence_zero
import timeline

# Preload just the expected font slot. The game must select it independently
# through the voice table or the test fails with a missing/silent voice.
SLOTS = {**dict(zip(range(0x6850, 0x6877), range(89, 128))),
         **dict(zip(range(0x6880, 0x688B), range(136, 147)))}
CASES = {0x6880: "01-hello", 0x6881: "02-sigh", 0x688A: "03-giggle",
         0x6850: "04-talon-sleep", 0x6851: "05-talon-surprise"}


def render(runner, effects, ident, name=None, mode=3):
    slot = SLOTS[ident]
    label, effect = effects[slot]
    require(effect and not effect["count"], "Expected a one-shot effect")
    seconds = effect["end"] / (32000 * effect["tuning"])
    tasks = 120 if ident == 0x6880 else math.ceil((seconds + 0.45) * 32000 / 544)
    require(tasks <= 705, "Preview exceeds 12 seconds")
    pcm, trace = sequence_zero.run(runner, effect, mode, ident, tasks)
    io, events = [], []
    for line in trace.splitlines():
        if line.startswith("io,"):
            io.append(tuple(map(int, line.split(",")[1:])))
        else:
            events.append(line)
    starts = [11, 194] if mode == 4 else [11]
    require([(t, ch, val & 255) for t, ch, port, val in io if port == 4] ==
            [(t, 14, ident & 255) for t in starts], f"{ident:#x} wrong channel or index")
    require([t for t, ch, port, val in io if port == 0 and val == 1] == starts, "Trigger mismatch")
    if mode == 5:
        require((29, 14, 0, 0) in io, "Stop not issued")
    _, _, _, _, voices, rows = sequence.inspect(pcm, "\n".join(events), label, tasks)
    require(voices and min(voices) == 11 and all(len(v) == 1 for v in voices.values()),
            f"{ident:#x} unexpected voice allocation")
    for t in starts:
        require(any(line.startswith(f"op,{t},2,") and line.endswith(",14,0") for line in events),
                "Expected a layer on the allocated channel")
    if name:
        timeline.save(name, pcm)
        path = timeline.OUTPUT / (name + ".csv")
        with path.open("w") as out:
            print(rows[0] + ",sfx_id,effect,port,value", file=out)
            for row in rows[1:]:
                print(f"{row},{ident:#06x},{slot},,", file=out)
            for t, ch, port, val in io:
                print(f"io,{t},{timeline.frame(t)},,,,,,,{ch},,,{ident:#06x},{slot},{port},{val}", file=out)
    print(f"[PASS] {ident:#06x} channel 14, slot {slot} ({label})", flush=True)
    return pcm


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    choice = parser.add_mutually_exclusive_group(required=True)
    choice.add_argument("--id", type=lambda value: int(value, 0))
    choice.add_argument("--test", action="store_true")
    choice.add_argument("--demos", action="store_true")
    choice.add_argument("--enemy", action="store_true")
    choice.add_argument("--layered", action="store_true")
    parser.add_argument("--stop", type=float, help="Stop at 0.1–9 seconds from preview start")
    parser.add_argument("--seed", type=lambda s: int(s, 0), default=0x12345678)
    parser.add_argument("--spec", type=specs.resolve, choices=sfx_scan.SPECS)
    parser.add_argument("--mix", choices=("dry", "full", "wet"), default="full")
    parser.add_argument("--echo", type=int, default=0)
    args = parser.parse_args()
    require(0 <= args.seed <= 0xffffffff, "Seed must be an unsigned 32-bit integer")
    if args.demos:
        return sfx_scan.demos(run_task.prepare_runner("seq0"))
    if args.enemy:
        return layered.enemy_suite(run_task.prepare_runner("seq0"))
    if args.layered:
        return layered.suite(run_task.prepare_runner("seq0"))
    if args.id is not None:
        if args.id not in sfx_scan.catalog():
            parser.error("Expected a non-dummy catalog ID including the 0x800 flag")
        timeline.OUTPUT = decode.BUILD / "rendered" / "sfx"
        name = f"sfx-{args.id:04X}"
        if args.spec is not None:
            print(f"Spec {args.spec} - {specs.NAMES[args.spec]} | {args.mix} | echo {args.echo}")
            name += f"-spec-{args.spec:02}-{args.mix}-{args.echo:03}"
        return sfx_scan.render(run_task.prepare_runner("seq0"), args.id, name,
                               args.seed, args.stop, args.mix, args.echo, args.spec or 0)
    effects = assets.load()
    runner = run_task.prepare_runner("seq0")
    timeline.OUTPUT = decode.BUILD / "rendered" / "sfx"
    single = render(runner, effects, 0x6880, CASES[0x6880])
    double = render(runner, effects, 0x6880, "06-hello-twice", 4)
    stop = render(runner, effects, 0x6880, "07-hello-stop", 5)
    for mode, pcm in enumerate((single, double), 1):
        require(sequence_zero.run(runner, effects[136][1], mode)[0] == pcm,
                "Manager differs from direct Sequence 0 control")
    require(stop[:16000] == single[:16000] and not any(stop[32000:]) and any(single[32000:]),
            "Stop failed to shorten the greeting")
    for ident in SLOTS:
        if ident != 0x6880:
            render(runner, effects, ident, CASES.get(ident))
    print("[PASS] 50 voice IDs, single and repeated PCM controls, explicit stop")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.SubprocessError) as error:
        sys.exit(f"SFX: {error}")
