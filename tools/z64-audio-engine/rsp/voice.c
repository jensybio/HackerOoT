// One isolated process per dry voice. CPU objects never overlay target RAM.
#include "voice.h"
#include "audio.h"
#include "../include/platform/command.h"

AudioContext gAudioCtx;
static Note voice;
static NoteSubEu sub;
static NoteSynthesisBuffers state;
static AdpcmBook book;
static AdpcmLoop loop;
static Sample sample;
static TunedSample tuned;
static s16 pcm[184 * 2];
static _Alignas(16) u8 compressed[VOICE_LIMIT + 64];
static int invalid;

static u32 VoiceAddress(const void* ptr) {
    __UINTPTR_TYPE__ offset = (__UINTPTR_TYPE__)ptr - (__UINTPTR_TYPE__)compressed;
    if (offset < sample.size + 64) return VOICE_DATA + offset;
    if (ptr == book.book) return VOICE_BOOK;
    if (ptr == state.adpcmdecState) return VOICE_STATE;
    if (ptr == state.finalResampleState) return VOICE_STATE + 32;
    if (ptr == pcm) return VOICE_PCM;
    invalid = 1;
    return 0;
}

void* AudioLoad_DmaSampleData(u32 addr, u32 size, s32 flags, u8* index, s32 medium) {
    invalid = 1;
    return NULL;
}

#include "playback.inc"
#include "synthesis.inc"

int VoiceStart(unsigned bytes, unsigned predictors, unsigned end, float rate, float volume, unsigned pan) {
    if (!bytes || bytes > VOICE_LIMIT || bytes % 9 || !end || end > bytes / 9 * 16 + 1 ||
        predictors < 1 || predictors > 8 || !(rate >= 0.125f && rate < 2.0f) ||
        !(volume >= 0 && volume <= 1) || pan > 127) return 0;
    gAudioCtx.numNotes = 1;
    gAudioCtx.notes = &voice;
    gAudioCtx.noteSubsEu = &sub;
    gAudioCtx.audioBufferParameters.ticksPerUpdate = 1;
    gAudioCtx.soundOutputMode = SOUND_OUTPUT_STEREO;
    book.header.order = 2;
    book.header.numPredictors = predictors;
    loop.header.end = end;
    sample.size = bytes;
    sample.medium = MEDIUM_RAM;
    sample.codec = CODEC_ADPCM;
    sample.sampleAddr = compressed;
    sample.loop = &loop;
    sample.book = &book;
    tuned.sample = &sample;
    tuned.tuning = rate;
    voice.synthesisState.synthesisBuffers = &state;
    voice.noteSubEu.bitField0.enabled = true;
    voice.noteSubEu.bitField0.needsInit = true;
    voice.noteSubEu.tunedSample = &tuned;
    NoteSubAttributes attrs = { 0 };
    attrs.frequency = rate;
    attrs.velocity = volume;
    attrs.pan = pan;
    Audio_InitNoteSub(&voice, &sub, &attrs);
    return sub.resamplingRateFixedPoint;
}

int VoiceTick(u8* bytes, unsigned frames, int* finished) {
    Acmd commands[VOICE_LIST_SIZE / 8];
    if (frames != 176 && frames != 184) return 0;
    // Each tick is submitted separately, so reload the DMEM book each time.
    gAudioCtx.curLoadedBook = NULL;
    Acmd* tail = AudioSynth_DoOneAudioUpdate(pcm, frames, commands, 0);
    if (invalid || tail <= commands || tail > commands + VOICE_LIST_SIZE / 8) return 0;
    for (Acmd* p = commands; p < tail; p++) {
        if ((p->words.w0 >> 24) == A_LOADBUFF &&
            (p->words.w1 < VOICE_DATA || p->words.w1 - VOICE_DATA +
             ((p->words.w0 >> 16) & 255) * 16 > sample.size + 64)) return 0;
        Z64_WriteCommand(bytes, p);
        bytes += 8;
    }
    *finished = voice.noteSubEu.bitField0.finished;
    return (tail - commands) * 8;
}
