"""Listening pairs and invariants for the original modulation path."""
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import assets
import expression
import instruments
from elf_reader import require
import run_task
import timeline

timeline.OUTPUT = timeline.decode.BUILD / "rendered" / "expression"


def main():
    for invalid in ({"bendRange": 5}, {"vibratoDelay": -1},
                    {"controls": [{"at": 0, "bend": 128}]},
                    {"controls": [{"at": .001}, {"at": .002}]},
                    {"glide": {"time": 0, "to": "G4"}}):
        try:
            expression.pack(dict(expression=invalid, instrument=52), 0, 0, 32000, timeline.schedule)
        except ValueError:
            continue
        raise ValueError(f"Accepted invalid expression {invalid}")
    try:
        instruments.parameters(dict(instrument=44, note="B5", expression={"glide": {"to": "C6", "time": 120}}))
    except ValueError as exc:
        require("codec 3" in str(exc), "Glide zone")
    else:
        raise ValueError("Glide ignored upper sample zone")
    runner = run_task.prepare_runner(True)
    effects = assets.load()
    tone = dict(instrument=52, note="C4", envelope="steady", volume=.45, stop=1.75)

    def take(name, doc):
        trace = []
        pcm = timeline.render(runner, effects, doc, trace=trace)
        require(any(pcm), "Silent take")
        for r in trace:
            rate = r["base_rate"] * r["bend"] * r["vibrato"] * r["glide"]
            require(abs(rate * 32768 - r["pitch_q15"]) < 1.01, "Pitch packing")
            require(timeline.frame(r["tick"]) == r["frame"], "Trace clock")
        timeline.save(name, pcm)
        expression.save(timeline.OUTPUT / (name + ".csv"), trace)
        return pcm, trace

    def single(name, **spec):
        return take(name, dict(duration=2.1, voices=[dict(tone, expression=spec)]))

    plain, base = single("01-steady")
    require(len({r["pitch_q15"] for r in base}) == 1, "Unstable pitch")
    bend, data = single("02-bend", controls=[
        dict(at=.3, bend=0), dict(at=.75, bend=127), dict(at=1.25, bend=-128), dict(at=1.65, bend=0)])
    factors = [r["bend"] for r in data]
    require(abs(max(factors)-1.122462) < 1e-6 and abs(min(factors)-.890899) < 1e-6 and
            factors[-1] == 1 and plain != bend, "Narrow bend")
    octave, _ = single("03-octave", bendRange=12, controls=[dict(at=0, bend=127)])
    require(octave == timeline.render(runner, effects, dict(duration=2.1, voices=[dict(tone, note="C5")])),
            "Full octave bend differs from C5")
    print("[PASS] Both pitch tables and octave PCM")
    vib, data = single("04-vibrato", vibratoDelay=5, controls=[dict(at=0, depth=32, rate=64)])
    values = [r["vibrato"] for r in data]
    require(all(x == 1 for x in values[:80]) and min(values) < .96 and max(values) > 1.04 and
            values[80:112] == values[112:144] and plain != vib, "Delayed sine or period")
    _, data = single("05-vibrato-ramp", controls=[
        dict(at=.2, depth=40, rate=36, ramp=6), dict(at=1, depth=0, rate=88, ramp=5)])
    require(max(x["vibrato"] for x in data) > 1.06 and
            all(r["vibrato"] == 1 for r in data if r["seconds"] > 1.5), "Vibrato ramps")
    for name, note, ratio in (("06-up", "C5", 2), ("07-down", "C3", .5)):
        _, data = single(name, glide=dict(to=note, time=210))
        glide = [r["glide"] for r in data]
        require(glide == sorted(glide, reverse=ratio < 1) and glide[-1] == ratio and
                0 < abs(glide[0]-ratio) and glide[180] == ratio, "Portamento")
    print("[PASS] Vibrato delay, rate, ramps and both glide directions")
    doc = json.loads(Path("tests/timelines/expression.json").read_text())
    pcm, trace = take("08-expression", doc)
    require(pcm == timeline.render(runner, effects, doc), "Trace changed PCM")
    second = [r for r in trace if r["event"] == 1]
    require(second and all(r["bend"] == r["vibrato"] == r["glide"] == 1 for r in second),
            "Modulation leaked to another voice")
    require(any(r["bend"] != 1 and r["vibrato"] != 1 and r["glide"] != 1 for r in trace),
            "Missing combined modulation")
    print("[PASS] Combined expression, independent voices and transparent trace")


if __name__ == "__main__":
    main()
