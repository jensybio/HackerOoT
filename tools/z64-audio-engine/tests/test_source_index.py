"""Source relationships, native-rate raw sample decoding and oscillator previews."""
from pathlib import Path
import struct
import sys
import tempfile
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import assets
import decode
from elf_reader import require
import source_index
import sfx_scan


def sample(n):
    return f"SampleBank_0_SAMPLE_0_{n}_Off"


def chunk(tag, data):
    return tag + struct.pack(">I", len(data)) + data + bytes(len(data) % 2)


def main():
    records = source_index.prepare()
    require(len(records) == 1153 and not any(r["partial"] for r in records.values()),
            "Incomplete dry baseline")
    expected = {
        0x6800: {126,127,128,129}, 0x6820: {168,169,170,171},
        0x6803: {134,135}, 0x6814: {130,131}, 0x6823: {176,177},
        0x6834: {172,173}, 0x6843: {92,210,211,212},
        0x5800: {114,115,116,117,118,119}, 0x5807: {114,115,116,117,118,119},
        0x0800: {20},
    }
    for ident, indices in expected.items():
        require(set(records[str(ident)]["sources"]) == {sample(n) for n in indices},
                f"Wrong source set {ident:#06x}")
    require(all(set(r["observed"]) <= set(r["sources"]) for r in records.values()),
            "Indexed source data lost observed source")
    for ident in sfx_scan.EMPTY_CHANNEL_IDS | {0x687C}:
        require(records[str(ident)]["sources"] == [], "Silent ID acquired sources")
    print("[PASS] 1,153 source records, voice variants, alternation, contextual ocarina and silent routes")
    # Independent runtime evidence: every simulated branch must be in the index.
    ref = source_index.run_task.prepare_runner("seq0")
    for ident in (0x6800, 0x6820, 0x6801, 0x6843):
        seen = set()
        for seed in range(1,17):
            _, rows, _, _ = sfx_scan.probe(ref, ident, seed)
            seen.update(r[5] for r in rows)
        require(seen == set(records[str(ident)]["sources"]), "Random branch index mismatch")
    print("[PASS] Four random voice sets match native playback across 16 seeds")
    for name in (sample(115), sample(201), "SampleBank_0_SAMPLE_ZORABAN_GIRL_HELLO_Off"):
        if not source_index.metadata(name)["available"]:
            print("[SKIP] Local AIFC not supplied:", name)
            continue
        rate, pcm = source_index.decode_source(name)
        original = assets.reference(source_index.paths()[name].read_bytes())
        require(rate == original["rate"] and len(pcm) == 2*original["frames"], "Incorrect raw format")
        with source_index.RawStream(name) as stream:
            stereo = b"".join(stream)
        require(stereo[::4] == pcm[::2] and stereo[1::4] == pcm[1::2]
                and stereo[2::4] == pcm[::2] and stereo[3::4] == pcm[1::2], "Mono duplication mismatch")
        print(f"[PASS] {name}: {rate} Hz, {len(pcm)//2} frames, full source once")
    # A local fixture for ADP5, using a built bank stream and a valid COMM
    # header. This verifies the actual half-ADPCM parser and decoder path,
    # including a non-engine sample rate, without requiring an extra upload.
    name, data = next((name, sample) for name, sample in source_index.inventory().items() if sample["small"])
    payload, book, _ = data["parts"]
    payload = decode.unpad(payload, True)
    frames = len(payload)//5*16
    rate = 16000
    comm = struct.pack(">HIHHQ", 1, frames, 16, 16383+13, rate << 50) + b"ADP5"
    appl = b"stoc\x0bVADPCMCODES" + struct.pack(">H", 1) + struct.pack(">HH", *struct.unpack(">II", book[:8])) + book[8:]
    body = b"AIFC" + chunk(b"COMM", comm) + chunk(b"APPL", appl) + chunk(b"SSND", bytes(8)+payload)
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp)/"source.aifc"
        path.write_bytes(b"FORM"+struct.pack(">I",len(body))+body)
        with patch.object(source_index, "paths", return_value={name:path}):
            got_rate, got_pcm = source_index.decode_source(name)
            require(got_rate == rate and got_pcm == decode.little_endian(decode.reference(payload,book,small=True)),
                    "ADP5 decode mismatch")
    print("[PASS] ADP5 full-source fixture at 16000 Hz")
    for i in range(8):
        rate, pcm = source_index.decode_source(f"wave-{i}")
        require(rate == 32000 and len(pcm) == 80000 and any(pcm), "Invalid oscillator")
    print("[PASS] Eight oscillator auditions")


if __name__ == "__main__":
    main()
