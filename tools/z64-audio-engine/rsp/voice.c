// CPU objects stay native. Each slot owns disjoint target buffers.
#include "voice.h"
#include "audio.h"
#include "../include/platform/command.h"

AudioContext gAudioCtx;
static Note notes[VOICES];
static NoteSubEu subs[VOICES];
typedef struct {
    VoiceEvent event;
    NoteSynthesisBuffers state;
    AdpcmBook book;
    AdpcmLoop loop;
    Sample sample;
    TunedSample tuned;
} Slot;
static Slot slots[VOICES];
static s16 pcm[184 * 2];
static _Alignas(16) u8 compressed[VOICES][VOICE_STRIDE];
static int invalid;
static EnvelopePoint attack[] = { { 60, 32000 }, { ADSR_HANG, 0 } };

static u32 VoiceAddress(const void* ptr) {
    if (ptr == pcm) return VOICE_PCM;
    for (unsigned i = 0; i < VOICES; i++) {
        Slot* s = slots + i;
        __UINTPTR_TYPE__ offset = (__UINTPTR_TYPE__)ptr - (__UINTPTR_TYPE__)compressed[i];
        if (offset < s->sample.size + 64) return VOICE_DATA + i * VOICE_STRIDE + offset;
        if (ptr == s->book.book) return VOICE_BOOK + 256 * i;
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

int VoiceStart(const VoiceEvent* e) {
    if (!e->size || e->size > VOICE_LIMIT || e->size % 9 || !e->end ||
        e->end > e->size / 9 * 16 + 1 || e->predictors < 1 || e->predictors > 8 ||
        !(e->rate >= 0.125f && e->rate < 2) || !(e->volume >= 0 && e->volume <= 1) ||
        e->pan > 127 || e->envelope > 2 || e->decay > 1 || e->looping > 1 ||
        (e->looping && (e->loopStart >= e->end || e->end - e->loopStart < 512))) return -1;
    unsigned i = 0;
    while (i < VOICES && notes[i].noteSubEu.bitField0.enabled) ++i;
    if (i == VOICES) return -1;
    Slot* s = &slots[i];
    *s = (Slot){ 0 };
    s->event = *e;
    s->book.header.order = 2;
    s->book.header.numPredictors = e->predictors;
    s->loop.header.start = e->loopStart;
    s->loop.header.end = e->end;
    s->loop.header.count = e->looping ? 0xFFFFFFFFu : 0;
    s->sample.size = e->size;
    s->sample.medium = MEDIUM_RAM;
    s->sample.codec = CODEC_ADPCM;
    s->sample.sampleAddr = compressed[i];
    s->sample.loop = &s->loop;
    s->sample.book = &s->book;
    s->tuned.sample = &s->sample;
    s->tuned.tuning = e->rate;
    Note* n = &notes[i];
    *n = (Note){ 0 };
    n->synthesisState.synthesisBuffers = &s->state;
    n->noteSubEu.bitField0.enabled = true;
    n->noteSubEu.bitField0.needsInit = true;
    n->noteSubEu.tunedSample = &s->tuned;
    AdsrState* a = &n->playbackState.adsr;
    Audio_AdsrInit(a, e->envelope == 2 ? attack : gDefaultEnvelope, NULL);
    a->action.s.state = ADSR_STATE_INITIAL;
    return i;
}

static void prepare(unsigned i, unsigned tick) {
    Note* n = &notes[i];
    VoiceEvent* e = &slots[i].event;
    AdsrState* a = &n->playbackState.adsr;
    if (tick == e->stop) {
        if (e->decay) {
            // AudioHeap_InitAdsrDecayTable, standard channel index 0xF0.
            a->fadeOutVel = (1.0f / 3) / (251 - 0xF0);
            a->action.s.decay = true;
        } else {
            a->fadeOutVel = gAudioCtx.audioBufferParameters.ticksPerUpdateInv;
            a->action.s.release = true;
        }
    }
    NoteSubAttributes attrs = { 0 };
    attrs.frequency = e->rate;
    attrs.velocity = e->volume * (e->envelope ? Audio_AdsrUpdate(a) : 1.0f);
    attrs.pan = e->pan;
    Audio_InitNoteSub(n, &subs[i], &attrs);
    n->noteSubEu.bitField0.needsInit = false;
}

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
            *active |= 1u << i;
        }
    }
    Acmd* tail = AudioSynth_DoOneAudioUpdate(pcm, frames, commands, 0);
    if (invalid || tail <= commands || tail >= commands + VOICE_LIST_SIZE / 8) return 0;
    unsigned count = 0;
    for (Acmd* p = commands; p < tail; p++) {
        unsigned op = p->words.w0 >> 24;
        if (op == A_LOADBUFF) {
            unsigned off = p->words.w1 - VOICE_DATA, i = off / VOICE_STRIDE;
            if (i >= VOICES || off % VOICE_STRIDE + ((p->words.w0 >> 16) & 255) * 16 >
                slots[i].sample.size + 64) return 0;
        }
        // Diagnostic single-voice capture, immediately before final resampling.
        if (tap && op == A_SETBUFF && p + 1 < tail && (p[1].words.w0 >> 24) == A_RESAMPLE) {
            if (*active != 1) return 0;
            Acmd save;
            aSaveBuffer(&save, p->words.w0 & 0xFFFF, VOICE_TAP, 256);
            Z64_WriteCommand(bytes + count, &save);
            count += 8;
        }
        Z64_WriteCommand(bytes + count, p);
        count += 8;
    }
    for (unsigned i = 0; i < VOICES; i++) {
        Note* n = &notes[i];
        if (n->noteSubEu.bitField0.finished ||
            (slots[i].event.envelope && n->playbackState.adsr.action.s.state == ADSR_STATE_DISABLED))
            n->noteSubEu.bitField0.enabled = false;
    }
    return count;
}
