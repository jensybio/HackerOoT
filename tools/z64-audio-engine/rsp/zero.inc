// Fixed, reviewed NTSC object. Never dispatch arbitrary bytecode.
#include "seq0.h"
static _Alignas(16) u8 program[sizeof(original)];
static unsigned mode, requestId, effectIndex = 136;
void ManagerStep(unsigned step, u16 id, unsigned mode);
void Audio_ResetSfx(void);
static SoundEffect effects[147];
static SoundFont fonts[2];

static Instrument loaded[3];
static Instrument* byId[92];
static unsigned loadedCount;

static int loadInstrument(const VoiceEvent* e, unsigned slot, const u8 zone[4]) {
    if (slot != loadedCount || slot >= 3) return -1;
    if (e->stop == 0x4809) return slot == 0 && !e->size && !e->predictors ? 0 : -1;
    unsigned id = e->keyPlusOne;
    unsigned lo = zone[0], hi = zone[1], part = zone[2], codec = zone[3];
    if (id >= ARRAY_COUNT(byId) || e->envelope != 3 || lo > hi || hi >= 128 ||
        part > 2 || (codec != CODEC_ADPCM && codec != CODEC_SMALL_ADPCM)) return -1;
    VoiceEvent data = *e;
    data.keyPlusOne = 0;
    if (mapSample(&data, slot, codec == CODEC_SMALL_ADPCM) < 0) return -1;
    Instrument* inst = byId[id];
    if (!inst) {
        inst = byId[id] = &loaded[slot];
        inst->normalRangeLo = lo;
        inst->normalRangeHi = hi;
        inst->adsrDecayIndex = e->decayIndex;
        inst->envelope = slots[slot].points;
    }
    if (lo != inst->normalRangeLo || hi != inst->normalRangeHi) return -1;
    TunedSample* dest = part == 0 ? &inst->lowPitchTunedSample :
                        part == 1 ? &inst->normalPitchTunedSample : &inst->highPitchTunedSample;
    if (dest->sample) return -1;
    *dest = slots[slot].tuned;
    loadedCount++;
    return slot;
}

static int validSet(unsigned id) {
    for (unsigned j = 0; j < ARRAY_COUNT(byId); j++) {
        Instrument* inst = byId[j];
        if (!inst) continue;
        if (!inst->normalPitchTunedSample.sample ||
            (inst->normalRangeLo && !inst->lowPitchTunedSample.sample) ||
            (inst->normalRangeHi < 127 && !inst->highPitchTunedSample.sample)) return 0;
    }
    if (byId[45] && (Audio_GetInstrumentTunedSample(byId[45], 62)->sample != byId[45]->normalPitchTunedSample.sample ||
                     Audio_GetInstrumentTunedSample(byId[45], 63)->sample != byId[45]->highPitchTunedSample.sample)) return 0;
    switch (id) {
        case 0x3801: return loadedCount == 1 && byId[1];
        case 0x38FF: return loadedCount == 1 && byId[10];
        case 0x3900: return loadedCount == 3 && byId[45] && byId[5];
        case 0x3901: return loadedCount == 1 && byId[5];
        case 0x3902: return loadedCount == 3 && byId[45] && byId[6];
        case 0x1801: return loadedCount == 1 && byId[27];
        case 0x4808: return loadedCount == 1 && byId[84];
        case 0x4809: return loadedCount == 0;
        case 0x2857: return loadedCount == 1 && byId[60];
        case 0x087A: return loadedCount == 3 && byId[60] && byId[13] && byId[68];
        default: return 0;
    }
}

static void initZero(void) {
    for (unsigned i = 0; i < sizeof(program); ++i) program[i] = original[i];
    // Native ADSR reads signed halfwords. Only convert reviewed envelopes.
    static const unsigned offsets[] = {0x65F0, 0x6680, 0x6694, 0x6714, 0x67F8, 0x6828, 0x698C, 0x6A9C};
    for (unsigned j = 0; j < ARRAY_COUNT(offsets); ++j) {
        for (unsigned i = offsets[j]; ; i += 4) {
            if (i >= offsets[j]+32) abort();
            program[i] = original[i+1];
            program[i+1] = original[i];
            program[i+2] = original[i+3];
            program[i+3] = original[i+2];
            if (original[i] == 255) break;
        }
    }
    unsigned font = (requestId >> 12) == 3;
    fonts[font].instruments = byId;
    fonts[font].numInstruments = font ? 51 : ARRAY_COUNT(byId);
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
    // Only the selected channel uses the live filter on this centered path.
    if (step > 2 || filter == (s16*)(program + 0x65D0)) voiceFilter = filter;
}
