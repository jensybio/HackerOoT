// Fixed, reviewed NTSC object. Never dispatch arbitrary bytecode.
#include "seq0.h"
static _Alignas(16) u8 program[sizeof(original)];
static unsigned mode, requestId, effectIndex = 136;
void ManagerStep(unsigned step, u16 id, unsigned mode);
void Audio_ResetSfx(void);
static SoundEffect effects[147];
static SoundFont fonts[2];

static Instrument loaded[ASSET_SLOTS];
static Drum drums[4];
static Drum* drumList[4];
static Instrument* byId[92];
static unsigned loadedCount;

extern void exit(int);
static void checkAsset(unsigned fontId, unsigned kind, unsigned id) {
    if (mode != 6) return;
    // The verified NULL slot is not a request for an unloaded sample.
    if (requestId == 0x687C && fontId == 0 && kind == 1 && id == 133 && emptyVoice133) {
        printf("empty_effect,0,133\n");
        return;
    }
    if (fontId != ((requestId >> 12) == 3) ||
        (kind == 2 && (fontId || id >= 4 || !drumList[id])) ||
        (!kind && (id >= ARRAY_COUNT(byId) || !byId[id])) ||
        (kind == 1 && (id >= ARRAY_COUNT(effects) || !effects[id].tunedSample.sample))) {
        printf("need,%u,%u,%u\n", fontId, kind, id);
        exit(42);
    }
}

static int loadInstrument(const VoiceEvent* e, unsigned slot, const u8 zone[4]) {
    if (slot != loadedCount || slot >= ASSET_SLOTS) return -1;
    if (!e->size) return slot == 0 && !e->predictors ? 0 : -1;
    unsigned id = e->keyPlusOne;
    unsigned lo = zone[0], hi = zone[1], part = zone[2], codec = zone[3];
    if ((id >= ARRAY_COUNT(byId) && (id < 192 || id >= 196) && (id < 256 || id - 256 >= ARRAY_COUNT(effects))) || e->envelope != 3 || lo > hi || hi >= 128 ||
        part > 2 || (codec != CODEC_ADPCM && codec != CODEC_SMALL_ADPCM)) return -1;
    VoiceEvent data = *e;
    data.keyPlusOne = 0;
    if (mapSample(&data, slot, codec == CODEC_SMALL_ADPCM) < 0) return -1;
    if (id >= 192 && id < 196) {
        Drum* d = drumList[id - 192] = &drums[id - 192];
        d->adsrDecayIndex = e->decayIndex;
        d->pan = lo;
        d->envelope = slots[slot].points;
        d->tunedSample = slots[slot].tuned;
        return loadedCount++;
    }
    if (id >= 256) {
        effects[id - 256].tunedSample = slots[slot].tuned;
        loadedCount++;
        return slot;
    }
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
    if (id == 0x3900 && byId[45] && (
        Audio_GetInstrumentTunedSample(byId[45], 62)->sample != byId[45]->normalPitchTunedSample.sample ||
        Audio_GetInstrumentTunedSample(byId[45], 63)->sample != byId[45]->highPitchTunedSample.sample)) {
        return 0;
    }
    for (unsigned j = 0; j < ARRAY_COUNT(knownIds); ++j)
        if (knownIds[j] == id) return 1;
    return 0;
}

static void initZero(void) {
    for (unsigned i = 0; i < sizeof(program); ++i) program[i] = original[i];
    // Contiguous EnvelopePoint region in the digest-pinned NTSC image.
    // Custom HoB channels begin immediately after the final hang point.
    for (unsigned i = 0x65F0; i < 0x6AA4; i += 2) {
        program[i] = original[i+1];
        program[i+1] = original[i];
    }
    unsigned font = (requestId >> 12) == 3;
    fonts[0].drums = drumList;
    fonts[0].numDrums = ARRAY_COUNT(drums);
    fonts[font].instruments = byId;
    fonts[font].numInstruments = font ? 51 : ARRAY_COUNT(byId);
    static u16 table[] = { 2, 0x0102, 0 };
    gAudioCtx.sequenceFontTable = (u8*)table;
    gAudioCtx.unk_2870 = (float)(REFRESH_RATE_NTSC * sequenceTicks) / sequenceRate / gAudioCtx.maxTempo;
    if (mode != 6) effects[effectIndex].tunedSample = slots[0].tuned;
    fonts[font].soundEffects = effects;
    fonts[font].numSfx = font ? 41 : ARRAY_COUNT(effects);
    gAudioCtx.soundFontList = fonts;
}

static void trigger(void) {
    if (mode >= 3) {
        if (step % sequenceTicks == 0) ManagerStep(step, requestId, mode);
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
    if (lo || hi) {
        printf("unsupported,Non-identity filter\n");
        exit(43);
    }
    for (unsigned i = 0; i < 8; ++i) filter[i] = gLowPassFilterData[i];
    // Different channels can reference separate copies of the same identity filter.
    for (unsigned i = 0; i < filterCount; ++i)
        if (identityFilters[i] == filter) return;
    if (filterCount == ARRAY_COUNT(identityFilters)) abort();
    identityFilters[filterCount++] = filter;
}
