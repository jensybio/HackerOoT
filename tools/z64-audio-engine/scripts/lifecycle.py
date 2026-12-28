"""Duration, gaps and release checks on the pinned centered SFX path."""
import wave

import run_task
import sfx_scan
import timeline
from elf_reader import require

NATURAL = ((0x087A, "magic-wind", 6.86), (0x2894, "stone-revival", 10.38),
           (0x682F, "link-sweat-kid", 6.15))
SUSTAINED = ((0x284F, "ship-bell"), (0x28E5, "cow-cry"), (0x1822, "sword-charge"),
             (0x2857, "wind-trap"), (0x28DA, "rain"), (0x280B, "magma-level"))


def take(runner, ident, name, stop=None):
    sfx_scan.render(runner, ident, name, stop=stop)
    with wave.open(str(timeline.OUTPUT / (name + ".wav")), "rb") as wav:
        pcm = wav.readframes(wav.getnframes())
    require(not any(pcm[-544*4:]), name + " missing quiet final task")
    return pcm


def main():
    runner = run_task.prepare_runner("seq0")
    timeline.OUTPUT = run_task.rsp.BUILD / "rendered" / "lifecycle"
    for i, (ident, name, minimum) in enumerate(NATURAL, 1):
        pcm = take(runner, ident, f"{i:02}-{name}")
        require(any(pcm[int(minimum * 128000):]), name + " ended early")
        require(len(pcm) < (minimum + 0.5) * 128000, name + " did not finish")
    for i, (ident, name) in enumerate(SUSTAINED, 4):
        pcm = take(runner, ident, f"{i:02}-{name}")
        require(any(pcm[2*128000:]), name + " missing later audio")
        if ident == 0x28E5:
            require(not any(pcm[:2*128000]), "Lost delayed cow entry")
        if i >= 6:
            short = take(runner, ident, f"{i:02}-{name}-short", 1.5)
            require(short[:128000] == pcm[:128000] and len(short) < len(pcm),
                    name + " stop changed attack or failed to shorten")
            require(any(short[192000:]), name + " lost release")
    print("[PASS] Natural endings, delayed entries and four paired stops")


if __name__ == "__main__":
    main()
