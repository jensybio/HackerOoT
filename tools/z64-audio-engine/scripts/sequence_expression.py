"""Verify native sequence expression against fixed timing and PCM observations."""
import struct

import decode
import run_task
import sequence
import timeline
from elf_reader import require

NAMES = ("01-bend", "02-vibrato", "03-glide-080", "04-glide-160",
         "05-pan-volume", "06-channels", "07-instruments", "08-tempo")


def tempo_starts():
    # Keep the fractional remainder across both tempo changes. The first
    # crossing uses the default 120 BPM before the score sets 80 BPM.
    acc, step = 0, 0
    starts = []
    for tick in range(24 * 36):
        bpm = 120 if tick == 0 or tick > 576 else 80 if tick <= 288 else 160
        steps = (10770 - acc + bpm*48 - 1) // (bpm*48)
        acc += steps*bpm*48 - 10770
        step += steps
        if tick % 36 == 0:
            starts.append(step - 1)
    return starts


def energy(pcm, step):
    window = pcm[4*timeline.frame(step):4*timeline.frame(step+10)]
    return [sum(x[ch]**2 for x in struct.iter_unpack(">hh", window)) for ch in range(2)]


def main():
    runner = run_task.prepare_runner(True)
    timeline.OUTPUT = decode.BUILD / "rendered" / "sequence-expression"
    for test, name in enumerate(NAMES, 7):
        pcm, log = sequence.render(runner, test)
        notes, _, _, routes, voices, rows = sequence.inspect(pcm, log, name, 640 if test == 14 else 180)
        starts = {12: [1, 61], 13: [1, 181], 14: tempo_starts()}.get(test, [1])
        require(notes == starts, f"{name} onset mismatch {notes}")
        require(routes == ([(0, 0), (1, 0)] if test == 12 else [(0, 0)] * len(notes)), "Routing")
        pitch = {t: v[0][2] for t, v in voices.items()}
        if test == 7:
            base = pitch[1]
            require(pitch[61] > base > pitch[121] and pitch[181] == base, "Bend/reset")
        elif test == 8:
            require(len({pitch[t] for t in range(1, 65)}) == 1 and
                    min(pitch.values()) < pitch[1] < max(pitch.values()), "Delayed vibrato")
        elif test in (9, 10):
            rates = list(pitch.values())
            require(rates == sorted(rates) and 1.48 < rates[-1]/base < 1.51, "Ascending fifth")
            arrival = rates.index(rates[-1])
            if test == 9:
                slow = arrival
            else:
                require(abs(2*arrival - slow) <= 3, "Tempo-relative portamento")
        elif test == 11:
            left, center, right = [energy(pcm, t) for t in (40, 120, 200)]
            require(left[0] > 4*left[1] and right[1] > 4*right[0] and
                    0.9 < center[0]/center[1] < 1.1 and sum(center) < sum(left)/2, "Stereo and gain")
        elif test == 12:
            low, high = sorted(voices[100], key=lambda v: v[2])
            require(low[0] > low[1] and high[1] > high[0] and
                    1.49 < high[2]/low[2] < 1.51, "Independent pan and transpose")
        elif test == 13:
            require(pitch[5] == pitch[185] and voices[185][0][0] > 3*voices[5][0][0],
                    "Instrument 53 should attack faster at the same pitch")
        else:
            require(all(sum(energy(pcm, t+10)) > 0 for t in notes), "Silent pulse")
        timeline.save(name, pcm)
        (timeline.OUTPUT / (name + ".csv")).write_text("\n".join(rows) + "\n")
        print(f"[PASS] {name}, {len(notes)} note starts")


if __name__ == "__main__":
    main()
