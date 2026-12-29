"""Audio spec 0 listening showcase and dry/return comparisons."""
from concurrent.futures import ThreadPoolExecutor

import run_task
import sfx_scan
import timeline
from elf_reader import require

CASES = (
    (0x6880, "01-hello"), (0x688A, "02-giggle"), (0x1801, "03-sword"),
    (0x3900, "04-dead-hand"), (0x2857, "05-wind-trap"),
    (0x480B, "06-hp-recover"), (0x481D, "07-demo-cut"),
)


def audition(runner, ident, name):
    stop = 1.5 if ident == 0x2857 else None
    def take(mix, echo=0):
        pcm, rows, _, last, when = sfx_scan.playback(runner, ident, stop=stop, mix=mix, echo=echo)
        if mix != "dry":
            expected = {0x480B: 0, 0x481D: 90}.get(ident, echo)
            require({r[6:] for r in rows} == {(1, expected)}, name + " unexpected bus/send")
        if stop:
            require(when and last > when, "Wind lost its release")
        require(not any(pcm[-544*4:]), name + " final task not silent")
        return pcm

    dry = take("dry")
    timeline.save(name + "-dry", dry)
    system = ident >> 12 == 4
    levels = (0, 32, 64, 96, 127) if ident in (0x6880, 0x688A, 0x1801) else (0, 96)
    full = {level: take("full", level) for level in levels}
    if system:
        require(full[0] == full[96], "Room echo changed system sound")
    else:
        require(full[0] == dry and len(set(full.values())) == len(levels), name + " echo sweep")
    wet = take("wet", 96)
    mixed = full[96]
    if ident == 0x480B:
        require(mixed == dry and not any(wet), "HP Recover should stay dry")
    else:
        require(len(wet) == len(mixed) and any(wet), name + " missing return")
        first = next(i // 4 for i, b in enumerate(dry) if b)
        reflection = next(i // 4 for i, b in enumerate(wet) if b)
        require(reflection >= first + 2048 and mixed[:reflection*4] == dry[:reflection*4],
                name + " premature reflection")
        end = (len(dry.rstrip(bytes(1))) + 3) & ~3
        require(any(wet[end:]) and wet[end:] == mixed[end:],
                name + " missing or altered reverb tail")
        timeline.save(name + "-wet-096", wet)
    for level, pcm in full.items():
        timeline.save(f"{name}-full-{level:03}", pcm)
    print("[PASS]", name, "dry/full/wet", flush=True)


if __name__ == "__main__":
    timeline.OUTPUT = run_task.rsp.BUILD / "rendered" / "reverb"
    runner = run_task.prepare_runner("seq0")
    with ThreadPoolExecutor(3) as pool:
        list(pool.map(lambda case: audition(runner, *case), CASES))
