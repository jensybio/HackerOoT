// Original queue, bank lists, priority selection and channel allocation.
#include "ultra64.h"
#include "audio.h"
#include "sfx.h"
#include "audiothread_cmd.h"
#undef IS_SEQUENCE_CHANNEL_VALID
#define IS_SEQUENCE_CHANNEL_VALID(ptr) ((ptr) != &gAudioCtx.sequenceChannelNone)
#include "sfx_manager.inc"

extern void abort(void);
extern int printf(const char*, ...);
Vec3f gSfxDefaultPos;
f32 gSfxDefaultFreqAndVolScale = 1.0f;
s8 gSfxDefaultReverb;
u8 gSfxRequestWriteIndex, gSfxRequestReadIndex, gSfxChannelLayout;
u16 D_801333D0;
SfxBankEntry* gSfxBanks[7] = {
    D_8016BAD0, D_8016BC80, D_8016BEC0, D_8016C2E0, D_8016C6A0, D_8016C820, D_8016C8B0
};
u8 gSfxBankSizes[] = {
    ARRAY_COUNT(D_8016BAD0), ARRAY_COUNT(D_8016BC80), ARRAY_COUNT(D_8016BEC0),
    ARRAY_COUNT(D_8016C2E0), ARRAY_COUNT(D_8016C6A0), ARRAY_COUNT(D_8016C820), ARRAY_COUNT(D_8016C8B0)
};
static u8 sAudioBaseFilter2, sAudioExtraFilter2;
static s8 sAudioEnvReverb, sAudioCodeReverb, sSpecReverb;
static int roomEnabled;
#include "sfx_data.inc"

// NTSC specs, centered stereo. No positional or gameplay overrides.
void ManagerRoom(unsigned id, unsigned echo, s16* rings, s16* history) {
    if (id >= ARRAY_COUNT(gAudioSpecs)) abort();
    AudioSpec* spec = &gAudioSpecs[id];
    if (spec->samplingFrequency != 32000 && spec->samplingFrequency != 22050) abort();
    if ((spec->numReverbs != 1 && spec->numReverbs != 2) || echo > 127) abort();
    roomEnabled = 1;
    sAudioEnvReverb = echo;
    sSpecReverb = sSpecReverbs[id];
    gAudioCtx.numSynthesisReverbs = spec->numReverbs;
    for (unsigned i = 0; i < spec->numReverbs; i++) {
        ReverbSettings* cfg = &spec->reverbSettings[i];
        SynthesisReverb* bus = &gAudioCtx.synthesisReverbs[i];
        unsigned rate = cfg->downsampleRate;
        if ((rate != 1 && !(i && rate == 2 && cfg->windowSize == 80)) ||
            !cfg->windowSize || cfg->windowSize > (i ? 64 * rate : 48) ||
            cfg->unk_6 || cfg->unk_10 != -1 || cfg->unk_8) abort();
        bus->leakLtr = cfg->leakLtr;
        bus->leakRtl = cfg->leakRtl;
        unsigned cutoff = cfg->lowPassFilterCutoffLeft;
        if (cutoff >= 16 || cutoff != cfg->lowPassFilterCutoffRight || (!i && cutoff)) abort();
        if (cutoff) {
            bus->filterLeft = bus->filterRight = &gLowPassFilterData[8 * cutoff];
            bus->filterLeftState = history;
            bus->filterRightState = history + 32;
        }
        bus->windowSize = bus->bufSizePerChan = cfg->windowSize * 64 / rate;
        bus->downsampleRate = rate;
        bus->decayRatio = cfg->decayRatio;
        bus->volume = cfg->volume;
        bus->unk_05 = cfg->unk_10;
        bus->unk_08 = cfg->unk_12;
        bus->useReverb = 8;
        bus->leftRingBuf = rings;
        bus->rightRingBuf = rings + bus->windowSize;
        rings += 2 * bus->windowSize;
        bus->framesToIgnore = 2;
        bus->resampleFlags = 1;
    }
}

static unsigned tick;
static int compactTrace;
void ManagerCompactTrace(void) { compactTrace = 1; }
static u32 randomState = 0x12345678;

// Deterministic substitute for the console's clock/AI-buffer entropy.
static u32 entropy;
static u32 mix32(u32 state) {
    state ^= state >> 16;
    state *= 0x7feb352du;
    state ^= state >> 15;
    state *= 0x846ca68bu;
    return state ^ (state >> 16);
}

void ManagerAdvanceRandom(void) {
    entropy += 0x9e3779b9u;
    gAudioCtx.audioRandom = mix32(entropy);
}

void ManagerSeed(u32 seed) {
    randomState = seed;
    entropy = seed ^ 0xa53c9e39u;
    ManagerAdvanceRandom();
}

// Reproducible offline clock instead of osGetCount.
u32 AudioThread_NextRandom(void) {
    randomState = (tick + 0x1234567u) * (randomState + tick / gAudioCtx.audioBufferParameters.ticksPerUpdate);
    randomState += gAudioCtx.audioRandom;
    return randomState;
}

void Audio_SetVolumeScale(u8 player, u8 index, u8 volume, u8 timer) {
    // No background players to duck during a centered timer preview.
    if (player != SEQ_PLAYER_BGM_MAIN && player != SEQ_PLAYER_BGM_SUB) abort();
}

void AudioThread_QueueCmdS8(u32 op, s8 value) {
    unsigned channel = (op >> 8) & 255, port = op & 255;
    if (op >> 24 != AUDIOCMD_OP_CHANNEL_SET_IO || ((op >> 16) & 255) != SEQ_PLAYER_SFX ||
        channel >= SEQ_NUM_CHANNELS || port >= 8) abort();
    gAudioCtx.seqPlayers[SEQ_PLAYER_SFX].channels[channel]->seqScriptIO[port] = value;
    if (!compactTrace) printf("io,%u,%u,%u,%d\n", tick, channel, port, (int)value);
}

// Only the dry centered message path. Commands are applied synchronously.
void Audio_SetSfxProperties(u8 bank, u8 index, u8 channel) {
    SfxBankEntry* entry = &gSfxBanks[bank][index];
    SequenceChannel* c = gAudioCtx.seqPlayers[SEQ_PLAYER_SFX].channels[channel];
    if (entry->posX != &gSfxDefaultPos.x || entry->dist != 0) abort();
    if (roomEnabled && bank != BANK_SYSTEM)
        c->targetReverbVol = Audio_ComputeSfxReverb(bank, index, channel);
    c->freqScale = Audio_ComputeSfxFreqScale(bank, index) * *entry->freqScale;
    c->changes.s.freqScale = true;
    AUDIOCMD_CHANNEL_SET_IO(SEQ_PLAYER_SFX, channel, 2, (s8)(127 * *entry->vol));
    AUDIOCMD_CHANNEL_SET_IO(SEQ_PLAYER_SFX, channel, 3, 0);
}

static unsigned stopTask;
static int started, live;
#include "gameplay.inc"

void ManagerStopAt(unsigned task) { stopTask = task; }
int ManagerFinished(void) { return started && !live && (!gameplayProfile || rhythmStopped); }

void ManagerStep(unsigned step, u16 id, unsigned mode) {
    tick = step - 1;
    unsigned task = step / gAudioCtx.audioBufferParameters.ticksPerUpdate;
    if (gameplayProfile) {
        gameplayStep(id, task);
    } else if (task == 4 || (mode == 4 && task == 65)) {
        SFX_PLAY_CENTERED(id);
    }
    if (!gameplayProfile && ((mode == 5 && task == 10) || (mode == 6 && live && task == stopTask))) {
        Audio_StopSfxById(id);
        if (mode == 6) printf("stop,%u\n", task);
    }
    Audio_ProcessSfxRequests();
    func_800F8F88();
    // The isolated preview owns one bank, including any gameplay gear layer.
    live = gSfxBanks[SFX_BANK(id)][0].next != 0xFF;
    started |= live || (gameplayProfile && rhythmStopped);
}
