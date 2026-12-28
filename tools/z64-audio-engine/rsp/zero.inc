// Fixed, reviewed NTSC object. Never dispatch arbitrary bytecode.
#include "seq0.h"
static _Alignas(16) u8 program[sizeof(original)];
static unsigned mode, requestId, effectIndex = 136;
void ManagerStep(unsigned step, u16 id, unsigned mode);
void Audio_ResetSfx(void);
static SoundEffect effects[147];
static SoundFont fonts[2];

static void initZero(void) {
    for (unsigned i = 0; i < sizeof(program); ++i) program[i] = original[i];
    // This voice handler uses one big-endian envelope followed by HANG.
    // Decode it in native storage while leaving instruction operands big-endian.
    for (unsigned i = 0x65F0; i < 0x65F8; i += 2) {
        program[i] = original[i+1];
        program[i+1] = original[i];
    }
    static u16 table[] = { 2, 0x0102, 0 };
    gAudioCtx.sequenceFontTable = (u8*)table;
    gAudioCtx.unk_2870 = 180.0f / 32000 / gAudioCtx.maxTempo;
    effects[effectIndex].tunedSample = slots[0].tuned;
    fonts[0].soundEffects = effects;
    fonts[0].numSfx = ARRAY_COUNT(effects);
    gAudioCtx.soundFontList = fonts;
}

static void trigger(void) {
    if (mode >= 3) {
        if (step % 3 == 0) ManagerStep(step, requestId, mode);
        return;
    }
    // The handler writes the filter operand at 0x5FE0 via STSEQ.
    if (step == 1 && program[0x5FE0] != 15) abort();
    if (step == 13 && program[0x5FE0] != (mode ? 0 : 15)) abort();
    if (step != 12 && step != 195) return;
    for (unsigned i = 0; i < 16; ++i) {
        if (!channels[i].enabled) abort();
    }
    if (!mode || (step == 195 && mode != 2)) return;
    SequenceChannel* c = &channels[14];
    c->seqScriptIO[2] = 127;
    c->seqScriptIO[3] = 0;
    c->seqScriptIO[4] = -128;
    c->seqScriptIO[0] = 1;
}

void* AudioHeap_SearchCaches(s32 type, s32 cache, s32 id) {
    if (type != FONT_TABLE || (unsigned)id > 1) abort();
    return &fonts[id];
}

void AudioHeap_LoadFilter(s16* filter, s32 lo, s32 hi) {
    if (lo || hi) abort();
    for (unsigned i = 0; i < 8; ++i) filter[i] = gLowPassFilterData[i];
    if (filter == (s16*)(program + 0x65D0)) voiceFilter = filter;
}
