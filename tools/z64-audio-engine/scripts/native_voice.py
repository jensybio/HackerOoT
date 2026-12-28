"""Generate private host copies. Never modify the ROM sources."""
import re
from pathlib import Path

root = Path(__file__).resolve().parents[1]
src = root.parents[1] / "src/audio/internal"
dest = root / "build"
s = (src / "synthesis.c").read_text()
for old, new in [
    ("u32 sampleAddr;", "__UINTPTR_TYPE__ sampleAddr;"),
    ("(u32)sample->sampleAddr", "(__UINTPTR_TYPE__)sample->sampleAddr"),
    ("(u32)sampleData &", "(__UINTPTR_TYPE__)sampleData &"),
]:
    if s.count(old) != 1:
        raise ValueError("Check host port at " + old)
    s = s.replace(old, new)

# Translate each DMA/state operand before the SDK packs a 32-bit word.
operands = {"aLoadBuffer": 1, "aSaveBuffer": 2, "aLoadADPCM": 2, "aADPCMdec": 2,
            "aResample": 3, "aSetLoop": 1, "aFilter": 3, "aS8Dec": 2}


def translate(match):
    name, body = match.groups()
    args = body.split(",")
    i = operands[name]
    args[i] = " VoiceAddress(" + args[i].strip() + ")"
    return name + "(" + ",".join(args) + ");"


s = re.sub(r"\b(" + "|".join(operands) + r")\(([^;]*)\);", translate, s)
if s.count("VoiceAddress(") != 30:
    raise ValueError("Review DMA operands after synthesis.c change")
(dest / "synthesis.inc").write_text(s)
# The three SDK casts in unrelated note allocation / font lookup paths
# also need pointer-width integers for host compilation.
p = (src / "playback.c").read_text()
for expr in ("playbackState->parentLayer", "gAudioCtx.soundFontList[fontId].drums",
             "gAudioCtx.soundFontList[fontId].soundEffects"):
    p = p.replace("(u32)" + expr, "(__UINTPTR_TYPE__)" + expr)
(dest / "playback.inc").write_text(p)
