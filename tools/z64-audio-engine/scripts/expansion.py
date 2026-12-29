"""Small listening suite plus explicit negative controls for the pinned image."""
import csv

import run_task
import sfx_scan
import timeline
from elf_reader import require

# Required source IDs are observed in active snapshots, not the preload list.
CASES = (
    (0x28DA, "rain", 195),
    (0x4836, "metronome", 193),
    (0x1822, "sword-charge", 134),
    (0x2825, "warp-hole", 68),
    (0x0857, "bound-magma", 35),
    (0x4804, "message-woman", 129),
    (0x4805, "message-man", 128),
    (0x480B, "hp-recover", 130),
    (0x28CC, "frog-grow-up", 133),
    (0x28E5, "cow-cry-lv", 73),
)


def suite(runner):
    timeline.OUTPUT = run_task.rsp.BUILD / "rendered" / "expansion"
    for i, (ident, label, expected) in enumerate(CASES, 1):
        name = f"{i:02}-{label}"
        sfx_scan.render(runner, ident, name)
        with (timeline.OUTPUT / (name + ".csv")).open() as trace:
            rows = list(csv.DictReader(trace))
        require(expected in {int(r["source_id"]) for r in rows}, name + " missing source")
        if ident == 0x28E5:
            require(int(rows[0]["step"]) >= 360, "Expected delayed entry")
        print(f"[PASS] {ident:#06x} {label}")
    for ident in sorted(sfx_scan.FORMERLY_BLOCKED_IDS):
        result = sfx_scan.scan(runner, ident)
        require(result[0] == "natural" and result[2] == ["SampleBank_0_SAMPLE_0_326_Off"],
                "Expected original legacy font routing")
    for ident in sorted(sfx_scan.EMPTY_CHANNEL_IDS | {0x687C}):
        require(sfx_scan.scan(runner, ident)[0] == "silent", "Expected silent route")
    print("[PASS] Three legacy font routes and five verified silent routes")


if __name__ == "__main__":
    suite(run_task.prepare_runner("seq0"))
