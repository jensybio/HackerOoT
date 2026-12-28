"""Cross-check every distinct small-ADPCM instrument/effect stream."""
import assets
import decode
import instruments
import run_task
from elf_reader import Object, require


def samples():
    bank = Object(assets.local("samplebanks/SampleBank_0.o").read_bytes())
    unique = {}
    for n in (0, 1):
        sf = Object(assets.local(f"soundfonts/Soundfont_{n}.o").read_bytes())
        font, targets = sf.relocate(bank)
        base, length = sf.absolute[f"SF{n}_SFX_LIST"]
        entries = [assets.read_effect(font, targets, bank.payload, i, True)
                   for i in range(base, base+length, 8)]
        entries.extend(s for inst in instruments.catalog(n, True) if inst for _, _, s in inst["zones"])
        for entry in entries:
            if entry and entry["small"]:
                data, book, _ = entry["parts"]
                unique[entry["offset"], book] = decode.unpad(data, True)
    return unique


def main():
    runner = run_task.prepare_runner()
    streams = samples()
    require(streams, "No small ADPCM streams")
    blocks = 0
    for (_, book), data in streams.items():
        oracle = decode.reference(data, book, small=True)
        decode.render(runner, data, book, oracle, 32, small=True)
        blocks += len(data)//5
    print(f"[PASS] Small ADPCM: {len(streams)} streams, {blocks} blocks, {blocks*16} PCM samples")


if __name__ == "__main__":
    main()
