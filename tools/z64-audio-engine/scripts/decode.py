"""Decode one built HoB ADPCM sample through aspMain and verify every task."""
import argparse
import hashlib
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import wave
import xml.etree.ElementTree as ET

import assets
from elf_reader import require
import run_task

BUILD = assets.ROOT / "build"


def reference(sample, book, small=False):
    """Scalar order-two VADPCM, signed residuals and Q11 coefficients."""
    order, count = struct.unpack(">II", book[:8])
    require(order == 2 and 1 <= count <= 8 and len(book) == 8 + count * 32,
            "Unsupported predictor book")
    stride = 5 if small else 9
    require(sample and len(sample) % stride == 0, "Incomplete ADPCM blocks")
    tables = list(struct.iter_unpack(">16h", book[8:]))
    history = [0, 0]
    output = bytearray()
    for pos in range(0, len(sample), stride):
        scale, index = divmod(sample[pos], 16)
        require(scale <= (14 if small else 12) and index < count, f"Bad block at byte {pos}")
        coeff = tables[index]
        bits = 2 if small else 4
        sign = 1 << (bits - 1)
        for offset in (pos + 1, pos + 1 + bits):
            codes = [(byte >> shift) & (2 * sign - 1)
                     for byte in sample[offset:offset+bits] for shift in range(8-bits, -1, -bits)]
            residual = [((code ^ sign) - sign) << scale for code in codes]
            group = []
            for i, value in enumerate(residual):
                prediction = history[0] * coeff[i] + history[1] * coeff[8+i]
                prediction += sum(residual[j] * coeff[7+i-j] for j in range(i))
                group.append(max(-32768, min(32767, value + (prediction >> 11))))
            history = group[-2:]
            output.extend(struct.pack(">8h", *group))
    return bytes(output)


def render(runner, sample, book, oracle, batch, small=False):
    stride = 5 if small else 9
    require(1 <= batch <= 32, "Invalid batch size")
    with tempfile.TemporaryDirectory(dir=BUILD) as tmp:
        packet, result = Path(tmp) / "input", Path(tmp) / "pcm"
        with packet.open("wb") as stream:
            stream.write(struct.pack(">BBI", batch | (128 if small else 0), (len(book)-8)//32, len(sample)//stride))
            stream.write(book[8:])
            for pos in range(0, len(sample)//stride, batch):
                stream.write(sample[pos*stride:(pos+batch)*stride])
                stream.write(oracle[pos*32:(pos+batch)*32])
        run_task.execute(*runner, packet, result, check=True)
        pcm = result.read_bytes()
        require(pcm == oracle, "PCM output mismatch")
        print(f"[PASS] {batch} blocks/task, PCM and history matched")
        return pcm


def little_endian(pcm):
    return b"".join(pcm[i:i+2][::-1] for i in range(0, len(pcm), 2))


def write_wav(path, rate, pcm):
    with wave.open(str(path), "wb") as out:
        out.setparams((1, 2, rate, 0, "NONE", ""))
        out.writeframes(little_endian(pcm))
    print(path)


def unpad(sample, small=False):
    if small:
        if len(sample) % 10 == 6 and sample[-1] == 0:
            return sample[:-1]
        require(len(sample) % 5 == 0, "Invalid small ADPCM padding")
        return sample
    # sampleconv pads an odd number of nine-byte blocks to even length.
    if len(sample) % 18 == 10 and sample[-1] == 0:
        return sample[:-1]
    require(len(sample) % 9 == 0, "Invalid ADPCM padding")
    return sample


def compare_sampleconv(path, pcm, rate):
    tool = Path(os.environ.get("SAMPLECONV") or assets.REPO / "tools/audio/sampleconv/sampleconv")
    if not tool.is_file():
        print("[SKIP] Optional sampleconv comparison unavailable")
        return
    with tempfile.TemporaryDirectory(dir=BUILD) as tmp:
        output = Path(tmp) / "reference.wav"
        subprocess.run([tool, "pcm16", path, output], check=True, timeout=10)
        with wave.open(str(output), "rb") as wav:
            require(wav.getparams()[:4] == (1, 2, rate, len(pcm)//2) and
                    wav.readframes(len(pcm)//2) == little_endian(pcm), "sampleconv mismatch")
    print("[PASS] sampleconv exact PCM match")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--font", type=int, choices=[0], default=0)
    parser.add_argument("--effect", type=int, default=136)
    parser.add_argument("--test", action="store_true")
    args = parser.parse_args()
    effects = assets.load()
    require(0 <= args.effect < len(effects), "Unknown effect")
    name, effect = effects[args.effect]
    require(effect and not effect["count"], "Select a non-looping sample")
    if args.test:
        assets.verify(name, effect)
    sample, book, _ = effect["parts"]
    if args.effect == 136:
        path = assets.local("samples/SampleBank_0/zoraban_girl_hello.aifc")
    else:
        bank = ET.parse(assets.local("samplebanks/SampleBank_0.xml"))
        key = effect["sample"][len("SampleBank_0_"):-4]
        node = bank.find(f".//Sample[@Name='{key}']")
        require(node is not None, "Missing sample in bank XML")
        path = assets.local("samples/SampleBank_0/" + Path(node.attrib["Path"]).name)
    ref = assets.reference(path.read_bytes())
    sample = unpad(sample)
    require(book == ref["book"] and sample == unpad(ref["sample"]), "Bank and AIFC disagree")
    oracle = reference(sample, book)
    runner = run_task.prepare_runner()
    for batch in ((1, 7, 32, 32) if args.test else (32,)):
        pcm = render(runner, sample, book, oracle, batch)
    frames, rate = ref["frames"], ref["rate"]
    require(0 < frames <= len(pcm)//2 and len(pcm)//2 - frames < 16, "Unexpected frame count")
    pcm = pcm[:frames * 2]
    print(f"{frames} frames at {rate} Hz, PCM16BE SHA256 {hashlib.sha256(pcm).hexdigest()}")
    if args.test:
        require(rate == 12000 and len(pcm) == 7104, "Unexpected greeting format")
        compare_sampleconv(path, pcm, rate)
        for label, other in effects:
            if label.startswith("SF0_EFFECT_ZORABAN_GIRL_") and label != name and other and not other["count"]:
                data, coeff, _ = other["parts"]
                data = unpad(data)
                print(label, flush=True)
                render(runner, data, coeff, reference(data, coeff), 32)
    target = BUILD / "rendered"
    target.mkdir(exist_ok=True)
    if args.test:
        write_wav(target / (name + ".reference.wav"), rate, oracle[:frames * 2])
    write_wav(target / (name + ".wav"), rate, pcm)


if __name__ == "__main__":
    try:
        main()
    except (ValueError, KeyError, OSError, subprocess.SubprocessError, ET.ParseError, wave.Error) as error:
        sys.exit(f"Decode failed: {error}")
