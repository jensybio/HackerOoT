// CPU objects stay native. Each slot owns disjoint target buffers.
#include "voice.h"
#include "audio.h"
#include "../include/platform/command.h"

AudioContext gAudioCtx;
VoiceTrace voiceTrace[VOICES];
static Note notes[VOICES];
static NoteSubEu subs[VOICES];
typedef struct {
    VoiceEvent event;
    Expression expression;
    SequenceChannel channel;
    SequenceLayer layer;
    unsigned cursor;
    EnvelopePoint points[8];
    NoteSynthesisBuffers state;
    AdpcmBook book;
    AdpcmLoop loop;
    Sample sample;
    TunedSample tuned;
} Slot;
static Slot slots[ASSET_SLOTS];
static s16 pcm[544 * 2];
static _Alignas(16) u8 compressed[ASSET_SLOTS][VOICE_STRIDE];
static int invalid;
static int compactTrace;
static int inspectTrace;
static void InspectNoteStart(Note* note, SequenceLayer* layer);
static void InspectNoteTick(Note* note, float base, float velocity, unsigned pan, float envelope);

static EnvelopePoint attack[] = { { 60, 32000 }, { ADSR_HANG, 0 } };

#ifdef Z64_SEQ0
static _Alignas(16) s16 roomRings[ROOM_BYTES / 2];
static _Alignas(16) s16 roomHistory[64];
_Static_assert(DMEM_2CH_SIZE == ROOM_BLOCK, "Unexpected stereo buffer size");
static _Alignas(16) s16 roomStage[2][3][ROOM_BLOCK / 2];
static _Alignas(16) u8 roomResample[2][32];
static unsigned roomMode;
static const void* identityFilters[16];
static unsigned filterCount;

static unsigned waveIndex(const void* ptr) {
    for (unsigned w = 0; w < 8; ++w)
        for (unsigned h = 0; h < 4; ++h)
            if (ptr == &gWaveSamples[w][64*h]) return 4*w + h;
    return 32;
}
#endif
static u32 VoiceAddress(const void* ptr) {
#ifdef Z64_SEQ0
    __UINTPTR_TYPE__ offset = (__UINTPTR_TYPE__)ptr - (__UINTPTR_TYPE__)roomRings;
    if (roomMode && offset < ROOM_BYTES) return ROOM_BASE + offset;
    if (roomMode) {
        SynthesisReverb* bus = &gAudioCtx.synthesisReverbs[1];
        if (bus->downsampleRate == 2) {
            offset = (__UINTPTR_TYPE__)ptr - (__UINTPTR_TYPE__)roomStage;
            if (offset < ROOM_STAGE_BYTES && offset % ROOM_BLOCK == 0) return ROOM_STAGE + offset;
            if (ptr == roomResample[0]) return ROOM_RESAMPLE;
            if (ptr == roomResample[1]) return ROOM_RESAMPLE + 32;
        }
        if (ptr && ptr == bus->filterLeft) return ROOM_FILTER;
        if (ptr == roomHistory) return ROOM_HISTORY;
        if (ptr == roomHistory + 32) return ROOM_HISTORY + 64;
    }
    unsigned wave = waveIndex(ptr);
    if (wave < 32) return VOICE_WAVE + wave*128;
    for (unsigned i = 0; i < filterCount; ++i)
        if (identityFilters[i] == ptr) return VOICE_FILTER;
    for (unsigned i = 0; i < VOICES; ++i) {
        // On release the game moves the identity filter into note-owned storage.
        if (filterCount && ptr == notes[i].playbackState.attributes.filterBuf) return VOICE_FILTER;
    }
#endif
    __UINTPTR_TYPE__ delta = (__UINTPTR_TYPE__)ptr - (__UINTPTR_TYPE__)pcm;
    if (delta < sizeof(pcm)) return VOICE_PCM + delta;
    for (unsigned i = 0; i < ASSET_SLOTS; i++) {
        Slot* s = slots + i;
        __UINTPTR_TYPE__ offset = (__UINTPTR_TYPE__)ptr - (__UINTPTR_TYPE__)compressed[i];
        if (offset < s->sample.size + 64) return VOICE_DATA + i * VOICE_STRIDE + offset;
        if (ptr == s->book.book) return VOICE_BOOK + 256 * i;
        if (ptr == s->state.mixEnvelopeState) return VOICE_HISTORY + 64*i;
        if (ptr == s->state.adpcmdecState) return VOICE_STATE + 64 * i;
        if (ptr == s->state.finalResampleState) return VOICE_STATE + 64 * i + 32;
        if (ptr == s->loop.predictorState) return VOICE_LOOP + 32 * i;
    }
    invalid = 1;
    return 0;
}

void* AudioLoad_DmaSampleData(u32 addr, u32 size, s32 flags, u8* index, s32 medium) {
    invalid = 1;
    return NULL;
}

#include "playback.inc"
#include "synthesis.inc"

// Equivalent to AudioHeap_InitAdsrDecayTable for the active NTSC tick count.
static float decayStep(unsigned index) {
    static const float shortTimes[] = { 0.75f, 0.66f, 0.5f, 0.33f, 0.25f };
    if (!index) return 0;
    float scale = index >= 251 ? shortTimes[index - 251] :
                  index >= 128 ? 251 - index :
                  index >= 16 ? 4 * (143 - index) : 60 * (23 - index);
    return gAudioCtx.audioBufferParameters.ticksPerUpdateInv / scale;
}

static int mapSample(const VoiceEvent* e, unsigned i, int small) {
    unsigned stride = small ? 5 : 9;
    if (e->keyPlusOne > 128 || e->decayIndex > 255) return -1;
    float rate = e->rate;
    if (e->keyPlusOne) rate *= gPitchFrequencies[e->keyPlusOne - 1];
    // Sequence instruments store base tuning, before pitch and resampling.
#ifdef Z64_SEQ0
    int validRate = e->envelope == 3 ? rate > 0 && rate < 64 : rate >= 0.125f && rate < 2;
#else
    int validRate = rate >= (small ? 0.03125f : 0.125f) && rate < 2;
#endif
    if (!e->size || e->size > VOICE_LIMIT || e->size % stride || !e->end ||
        e->end > e->size / stride * 16 + (small ? 3 : 1) || e->predictors < 1 || e->predictors > 8 ||
        !validRate || !(e->volume >= 0 && e->volume <= 1) ||
        e->pan > 127 || e->envelope > 3 || e->decay > 1 || e->looping > 1 ||
        (e->looping && (e->loopStart >= e->end || e->end - e->loopStart < 512))) return -1;
    if (i >= ASSET_SLOTS) return -1;
    Slot* s = &slots[i];
    *s = (Slot){ 0 };
    s->event = *e;
    s->event.rate = rate;
    s->book.header.order = 2;
    s->book.header.numPredictors = e->predictors;
    s->loop.header.start = e->loopStart;
    s->loop.header.end = e->end;
    s->loop.header.count = e->looping ? 0xFFFFFFFFu : 0;
    s->sample.size = e->size;
    s->sample.medium = MEDIUM_RAM;
    s->sample.codec = small ? CODEC_SMALL_ADPCM : CODEC_ADPCM;
    s->sample.sampleAddr = compressed[i];
    s->sample.loop = &s->loop;
    s->sample.book = &s->book;
    s->tuned.sample = &s->sample;
    s->tuned.tuning = e->rate;
    if (e->envelope == 3) {
        EnvelopePoint* points = s->points;
        for (unsigned j = 0; j < 8; ++j) {
            points[j].delay = e->points[j][0];
            points[j].arg = e->points[j][1];
            if (points[j].delay == ADSR_HANG || points[j].delay == ADSR_DISABLE) break;
            if (points[j].delay < 0 || points[j].arg < 0 || j == 7) return -1;
        }
    }
    return i;
}

static int loadSample(const VoiceEvent* e) {
    unsigned i = 0;
    while (i < VOICES && notes[i].noteSubEu.bitField0.enabled) ++i;
    return i == VOICES ? -1 : mapSample(e, i, 0);
}

void WaveBank(u8* dest) {
    for (unsigned j = 0; j < WAVE_BYTES / 2; j++) {
        u16 sample = gWaveSamples[j / 256][j % 256];
        dest[2*j] = sample >> 8;
        dest[2*j+1] = sample;
    }
}

int VoiceStart(const VoiceEvent* e, const Expression* x) {
    if (x->range > 1 || x->delay > 255 || x->target > 127 || x->time > 255 ||
        x->count > 16 || (x->time && !e->keyPlusOne)) return -1;
    for (unsigned j = 0; j < x->count; ++j) {
        const Control* c = x->controls + j;
        if (c->bend < -128 || c->bend > 127 || c->depth > 255 || c->rate > 255 ||
            c->ramp > 255 || c->tick > 2200 ||
            (j ? c->tick <= x->controls[j-1].tick : c->tick != e->start)) return -1;
    }
    int i = loadSample(e);
    if (i < 0) return -1;
    Slot* s = &slots[i];
    float rate = s->event.rate;
    Note* n = &notes[i];
    *n = (Note){ 0 };
    n->synthesisState.synthesisBuffers = &s->state;
    n->noteSubEu.bitField0.enabled = true;
    n->noteSubEu.bitField0.needsInit = true;
    n->noteSubEu.tunedSample = &s->tuned;
    s->expression = *x;
    n->playbackState.parentLayer = &s->layer;
    s->layer.channel = &s->channel;
    if (x->time) {
        // Non-tempo-relative mode 2, using the logical three-tick update.
        Portamento* port = &s->layer.portamento;
        port->mode = 2;
        port->extent = (gPitchFrequencies[x->target] * e->rate) / rate - 1.0f;
        unsigned speed = 0x20000 / (3 * x->time);
        port->speed = speed > 0x7fff ? 0x7fff : speed;
    }
    Audio_NotePortamentoInit(n);
    if (x->count) {
        s->channel.vibratoDepthTarget = x->controls[0].depth * 8;
        s->channel.vibratoRateTarget = x->controls[0].rate * 32;
        s->channel.vibratoDelay = x->delay * 16;
    }
    Audio_NoteVibratoInit(n);
    AdsrState* a = &n->playbackState.adsr;
    EnvelopePoint* points = e->envelope == 2 ? attack : gDefaultEnvelope;
    if (e->envelope == 3) points = s->points;
    Audio_AdsrInit(a, points, NULL);
    a->action.s.state = ADSR_STATE_INITIAL;
    return i;
}

static float updateExpression(Slot* s, Note* n, unsigned tick) {
    Expression* x = &s->expression;
    if (!x->count) return 1.0f;
    Control* c = &x->controls[s->cursor];
    if (s->cursor + 1 < x->count && tick == c[1].tick) {
        s->cursor++;
        c++;
        VibratoState* vib = &n->playbackState.vibratoState;
        if (s->channel.vibratoDepthTarget != c->depth * 8) {
            s->channel.vibratoDepthTarget = c->depth * 8;
            vib->depthChangeTimer = c->ramp * 16;
        }
        if (s->channel.vibratoRateTarget != c->rate * 32) {
            s->channel.vibratoRateTarget = c->rate * 32;
            vib->rateChangeTimer = c->ramp * 16;
        }
    }
    int bend = c->bend;
    if (s->cursor + 1 < x->count) {
        bend += (c[1].bend - c->bend) * (int)(tick - c->tick) / (int)(c[1].tick - c->tick);
    }
    Audio_NoteVibratoUpdate(n);
    return x->range ? gBendPitchOneOctaveFrequencies[128 + bend]
                    : gBendPitchTwoSemitonesFrequencies[128 + bend];
}

static void prepare(unsigned i, unsigned tick) {
    Note* n = &notes[i];
    VoiceEvent* e = &slots[i].event;
    AdsrState* a = &n->playbackState.adsr;
    if (tick == e->stop) {
        if (e->decay) {
            a->fadeOutVel = decayStep(e->decayIndex);
            a->action.s.decay = true;
        } else {
            a->fadeOutVel = gAudioCtx.audioBufferParameters.ticksPerUpdateInv;
            a->action.s.release = true;
        }
    }
    NoteSubAttributes attrs = { 0 };
    float bend = updateExpression(&slots[i], n, tick);
    float vib = n->playbackState.vibratoFreqScale;
    float glide = n->playbackState.portamentoFreqScale;
    attrs.frequency = (e->rate * bend) * (vib * glide);
    if (!(attrs.frequency >= 0.125f && attrs.frequency < 2)) {
        invalid = 1;
        return;
    }
    attrs.velocity = e->volume * (e->envelope ? Audio_AdsrUpdate(a) : 1.0f);
    attrs.pan = e->pan;
    Audio_InitNoteSub(n, &subs[i], &attrs);
    voiceTrace[i] = (VoiceTrace){ slots[i].expression.id, subs[i].resamplingRateFixedPoint,
        attrs.pan, subs[i].targetVolLeft, subs[i].targetVolRight,
        e->rate, bend, vib, glide, attrs.velocity };
    n->noteSubEu.bitField0.needsInit = false;
}

static int serialize(u8*, Acmd*, Acmd*, unsigned, int);

int VoiceTick(u8* bytes, unsigned frames, unsigned tick, unsigned* active, int tap) {
    Acmd commands[VOICE_LIST_SIZE / 8];
    if (frames != 176 && frames != 184) return 0;
    gAudioCtx.numNotes = VOICES;
    gAudioCtx.notes = notes;
    gAudioCtx.noteSubsEu = subs;
    // One snapshot per submission. ADSR tracks three logical NTSC ticks.
    gAudioCtx.audioBufferParameters.ticksPerUpdate = 1;
    gAudioCtx.audioBufferParameters.ticksPerUpdateScaled = 0.75f;
    gAudioCtx.audioBufferParameters.ticksPerUpdateInv = 1.0f / 3;
    gAudioCtx.soundOutputMode = SOUND_OUTPUT_STEREO;
    gAudioCtx.curLoadedBook = NULL;
    *active = 0;
    for (unsigned i = 0; i < VOICES; ++i) {
        subs[i] = (NoteSubEu){ 0 };
        if (notes[i].noteSubEu.bitField0.enabled) {
            prepare(i, tick);
            if (invalid) return 0;
            *active |= 1u << i;
        }
    }
    Acmd* tail = AudioSynth_DoOneAudioUpdate(pcm, frames, commands, 0);
    int count = serialize(bytes, commands, tail, *active, tap);
    for (unsigned i = 0; i < VOICES; i++) {
        Note* n = &notes[i];
        if (n->noteSubEu.bitField0.finished ||
            (slots[i].event.envelope && n->playbackState.adsr.action.s.state == ADSR_STATE_DISABLED))
            n->noteSubEu.bitField0.enabled = false;
    }
    return count;
}

static int serialize(u8* bytes, Acmd* commands, Acmd* tail, unsigned active, int tap) {
    if (invalid || tail <= commands || tail >= commands + VOICE_LIST_SIZE / 8) return 0;
    unsigned count = 0;
    for (Acmd* p = commands; p < tail; p++) {
        unsigned op = p->words.w0 >> 24;
#ifdef Z64_SEQ0
        if (roomMode && (op == A_LOADBUFF || op == A_SAVEBUFF) && p->words.w1 >= ROOM_BASE) {
            unsigned size = ((p->words.w0 >> 16) & 255) * 16;
            int half = gAudioCtx.synthesisReverbs[1].downsampleRate == 2;
            if (p->words.w1 >= ROOM_STAGE) {
                unsigned slot = p->words.w1 - ROOM_STAGE;
                if (!half || op != A_SAVEBUFF || size != ROOM_BLOCK ||
                    slot >= ROOM_STAGE_BYTES || slot % ROOM_BLOCK) return 0;
            } else {
                unsigned off = p->words.w1 - ROOM_BASE;
                unsigned first = gAudioCtx.synthesisReverbs[0].windowSize * 2;
                unsigned second = gAudioCtx.synthesisReverbs[1].windowSize * 2;
                if (off >= 2 * (first + second)) return 0;
                unsigned bytesLeft = off < 2 * first ? first - off % first : second - (off - 2 * first) % second;
                // Half-rate loads prefetch a full channel. The wrap command replaces
                // the unused suffix before resampling. Never extend a write.
                if (off + size > ROOM_BYTES || (size > bytesLeft &&
                    !(half && off >= 2 * first && op == A_LOADBUFF && size == DMEM_1CH_SIZE))) return 0;
            }
        } else if (roomMode == 2 && op == A_ENVMIXER) {
            // Wet audition only. Send the direct pair to unused scratch after resampling.
            // Keep the original wet destinations, mixer ramps and feedback untouched.
            if (p->words.w1 != sEnvMixerDefaultDmemDests ||
                ((p->words.w0 >> 16) & 255) != DMEM_TEMP >> 4) return 0;
            p->words.w1 = AUDIO_MK_CMD(0x58, 0x72, DMEM_WET_LEFT_CH >> 4, DMEM_WET_RIGHT_CH >> 4);
        } else
#endif
        if (op == A_LOADBUFF && !(p->words.w1 >= VOICE_WAVE && p->words.w1 < VOICE_WAVE + WAVE_BYTES &&
                                  ((p->words.w0 >> 16) & 255) == 8)) {
            unsigned off = p->words.w1 - VOICE_DATA, i = off / VOICE_STRIDE;
            if (i >= ASSET_SLOTS || off % VOICE_STRIDE + ((p->words.w0 >> 16) & 255) * 16 >
                slots[i].sample.size + 64) return 0;
        }
        // Diagnostic single-voice capture, immediately before final resampling.
        if (tap && op == A_SETBUFF && p + 1 < tail && (p[1].words.w0 >> 24) == A_RESAMPLE) {
            if (active != 1) return 0;
            Acmd save;
            aSaveBuffer(&save, p->words.w0 & 0xFFFF, VOICE_TAP, 256);
            Z64_WriteCommand(bytes + count, &save);
            count += 8;
        }
        Z64_WriteCommand(bytes + count, p);
        count += 8;
    }
    return count;
}

#include "sequence.inc"
