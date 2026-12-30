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

# These fixtures only contain native layer pointers. A low host address
# (e.g. a non-PIE binary) is not evidence of an unrelocated ROM pointer.
guard = "(__UINTPTR_TYPE__)playbackState->parentLayer < 0x7FFFFFFF"
if p.count(guard) != 1:
    raise ValueError("Check playback parent guard")
p = p.replace(guard, "playbackState->parentLayer == NULL")
p = p.replace("(__UINTPTR_TYPE__)gAudioCtx.soundFontList[fontId].soundEffects < AUDIO_RELOCATED_ADDRESS_START",
              "gAudioCtx.soundFontList[fontId].soundEffects == NULL")
p = p.replace("(__UINTPTR_TYPE__)gAudioCtx.soundFontList[fontId].drums < AUDIO_RELOCATED_ADDRESS_START",
              "gAudioCtx.soundFontList[fontId].drums == NULL")
# Observe the original two-part saturation branch without changing its math.
limit = "if (resamplingRateInput > 3.99996f) {"
if p.count(limit) != 1:
    raise ValueError("Check original resampling ceiling")
p = p.replace(limit, limit + """
#ifdef Z64_SEQ0
            extern int printf(const char*, ...);
            if (!compactTrace) printf("clamp,%.8f\\n", (double)resamplingRateInput);
#endif""")
# Capture ownership at allocation, and the actual per-update parameters before
# the original modulation/envelope multiplication. Never change ROM sources.
for old, new in [
    ("    sub->bitField1.reverbIndex = layer->channel->reverbIndex & 3;",
     "    sub->bitField1.reverbIndex = layer->channel->reverbIndex & 3;\n"
     "    if (inspectTrace) InspectNoteStart(note, layer);"),
    ("            subAttrs.frequency *= playbackState->vibratoFreqScale",
     "            if (inspectTrace) InspectNoteTick(note, subAttrs.frequency, subAttrs.velocity, subAttrs.pan, scale);\n"
     "            subAttrs.frequency *= playbackState->vibratoFreqScale"),
]:
    if p.count(old) != 1:
        raise ValueError("Review note inspection hook")
    p = p.replace(old, new)
(dest / "playback.inc").write_text(p)


q = (src / "seqplayer.c").read_text()
for old, new in [
    ('#include "audio.h"', '''#include "audio.h"
#undef IS_SEQUENCE_CHANNEL_VALID
#define IS_SEQUENCE_CHANNEL_VALID(ptr) ((ptr) != &gAudioCtx.sequenceChannelNone)
extern void SequenceOp(unsigned kind, SeqScriptState* state);
extern void SequenceStep(unsigned sub);
extern int SequenceLegacyFontSelector(unsigned selector, unsigned count, SeqScriptState* state);'''),
    ("        cmd = AudioSeq_ScriptReadU8(state);\n\n        // To be processed",
     "        SequenceOp(2, state);\n        cmd = AudioSeq_ScriptReadU8(state);\n\n        // To be processed"),
    ("u8 cmd = AudioSeq_ScriptReadU8(scriptState);",
     "SequenceOp(1, scriptState);\n        u8 cmd = AudioSeq_ScriptReadU8(scriptState);"),
    ("while (true) {\n            cmd = AudioSeq_ScriptReadU8(seqScript);",
     "while (true) {\n            SequenceOp(0, seqScript);\n            cmd = AudioSeq_ScriptReadU8(seqScript);"),
    ("    gAudioCtx.noteSubEuOffset =", "    SequenceStep(arg0);\n    gAudioCtx.noteSubEuOffset ="),
]:
    if q.count(old) != 1:
        raise ValueError("Review sequence instrumentation at " + old)
    q = q.replace(old, new)
# Observe real lookups before a missing asset changes the script path.
for token, kind, arg in [("Audio_GetInstrumentInner(channel->fontId, instId)", 0, "instId"),
                         ("Audio_GetSoundEffect(channel->fontId, sfxId)", 1, "sfxId"),
                         ("Audio_GetDrum(channel->fontId, semitone)", 2, "semitone")]:
    if q.count(token) != 1:
        raise ValueError("Review lookup " + token)
    q = q.replace(token, f"(CHECK_ASSET(channel->fontId, {kind}, {arg}), {token})")
q = """#ifdef Z64_SEQ0
static void checkAsset(unsigned, unsigned, unsigned);
#define CHECK_ASSET checkAsset
#else
#define CHECK_ASSET(...) ((void)0)
#endif
""" + q
lookup = "cmd = gAudioCtx.sequenceFontTable[cmdArgU16 + lowBits - cmd];"
if q.count(lookup) != 2:
    raise ValueError("Review sequence font selectors")
q = q.replace(lookup, """if (cmd >= lowBits) {
                            int font = SequenceLegacyFontSelector(cmd, lowBits, scriptState);
                            if (font < 0) {
                                printf("unsupported,Invalid font selector %u\\n", (unsigned)cmd);
                                exit(43);
                            }
                            cmd = (u8)font;
                        } else {
                            """ + lookup + """
                        }""")
q = "extern int printf(const char*, ...);\nextern void exit(int);\n" + q
# The interpreter has direct byte reads as well as read helpers. Instrument
# both so self-modified operands are observed at their actual read, including
# variable-length notes; no speculative reads or static reconstruction.
read = "*(state->pc++)"
if q.count(read) != 13:
    raise ValueError("Review sequence byte reads")
q = q.replace(read, "InspectByte(state)")
q = q.replace('extern void SequenceOp(unsigned kind, SeqScriptState* state);',
    """extern void SequenceOp(unsigned kind, SeqScriptState* state);
static void InspectRead(SeqScriptState* state, u8* address, u8 value);
static inline u8 InspectByte(SeqScriptState* state) {
    u8* address = state->pc++;
    u8 value = *address;
    if (inspectTrace) InspectRead(state, address, value);
    return value;
}""")
(dest / "seqplayer.c").write_text(q)
