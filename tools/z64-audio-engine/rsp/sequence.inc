// One closed, local instrument fixture per runner process. No user bytecode.
#include "seqplayer.c"

extern int printf(const char*, ...);
extern void abort(void);

static SequenceChannel channels[SEQ_NUM_CHANNELS];
static unsigned playerIndex;
static unsigned channelCount, bufferCount, step, budget;
static unsigned sequenceRate = 32000, sequenceTicks = 3;
#ifdef Z64_SEQ0
static u8 seenSources[512][3];
#endif
static NoteSubEu snapshots[3 * VOICES];
static float decayTable[256];
static SoundFont font;
static Instrument ocarina;
static Instrument* instruments[54];
#ifdef Z64_SEQ0
#include "zero.inc"
#else
static u8 program[192];
#endif

// Separate inspection-only state. Ownership persists through release tails
// even if a layer itself is returned to the free pool.
static SeqScriptState* inspectedScript;
static int inspectChannel[VOICES], inspectLayer[VOICES];
static unsigned inspectGeneration[VOICES];

static void InspectRead(SeqScriptState* state, u8* address, u8 value) {
    if (state == inspectedScript)
        printf("read,%u,%u\n", (unsigned)(address - program), (unsigned)value);
}

static void InspectNoteStart(Note* note, SequenceLayer* layer) {
    unsigned slot = note - notes;
    if (slot >= VOICES) return;
    inspectChannel[slot] = inspectLayer[slot] = -1;
    inspectGeneration[slot]++;
    for (int c = 0; c < SEQ_NUM_CHANNELS; ++c) {
        SequenceChannel* channel = gAudioCtx.seqPlayers[playerIndex].channels[c];
        for (int l = 0; l < ARRAY_COUNT(channel->layers); ++l) {
            if (channel->layers[l] == layer) {
                inspectChannel[slot] = c;
                inspectLayer[slot] = l;
            }
        }
    }
}

static void InspectNoteTick(Note* note, float base, float velocity, unsigned pan, float envelope) {
    unsigned slot = note - notes;
    if (slot >= VOICES || !inspectGeneration[slot]) return;
    NotePlaybackState* p = &note->playbackState;
    SequenceLayer* layer = p->parentLayer;
    int held = !p->unk_04 && layer != NO_LAYER && layer != NULL;
    float channelPitch = held ? layer->channel->freqScale : -1;
    float layerBend = held ? layer->bend : -1;
    printf("param,%u,%u,%u,%d,%d,%.9g,%.9g,%.9g,%.9g,%.9g,%u,%u,%.9g,%.9g\n",
           step - 1, slot, inspectGeneration[slot], inspectChannel[slot], inspectLayer[slot],
           (double)base, (double)p->vibratoFreqScale, (double)p->portamentoFreqScale,
           (double)velocity, (double)envelope, pan, (unsigned)p->adsr.action.s.state, (double)channelPitch, (double)layerBend);
}

// Only the digest-reviewed channel fallthrough may consult the legacy
// offset-table byte, derived from the actual local SequenceFontTable.
int SequenceLegacyFontSelector(unsigned selector, unsigned count, SeqScriptState* state) {
#ifdef Z64_SEQ0
    if (mode == 6 && selector == 126 && count == 2 &&
        (requestId == 0x3914 || requestId == 0x3919 || requestId == 0x393B) &&
        state->pc == program + 0x482B) {
        return legacyFont126;
    }
#endif
    return -1;
}

void SequenceStep(unsigned sub) {
    if (sub != sequenceTicks - 1 - step % sequenceTicks) abort();
    step++;
    budget = 64;
#ifdef Z64_SEQ0
    budget = 1024;
    trigger();
#endif
}

void SequenceOp(unsigned kind, SeqScriptState* state) {
    __UINTPTR_TYPE__ pc = (__UINTPTR_TYPE__)state->pc - (__UINTPTR_TYPE__)program;
    if (!budget-- || pc >= sizeof(program) - 4 || state->depth >= ARRAY_COUNT(state->stack)) abort();
    if (compactTrace) return;
    int channel = -1, layer = -1;
    for (int i = 0; kind && i < SEQ_NUM_CHANNELS; ++i) {
        SequenceChannel* c = gAudioCtx.seqPlayers[playerIndex].channels[i];
        if (kind == 1 && state == &c->scriptState) channel = i;
        for (int j = 0; kind == 2 && j < ARRAY_COUNT(c->layers); ++j) {
            if (c->layers[j] && state == &c->layers[j]->scriptState) {
                channel = i;
                layer = j;
            }
        }
    }
    if (inspectTrace) inspectedScript = state;
    printf("op,%u,%u,%u,%u,%d,%d\n", step - 1, kind, (unsigned)pc, (unsigned)*state->pc, channel, layer);
}

// Only the allocations made by the two original initializers are supported.
void* AudioHeap_AllocZeroed(AudioAllocPool* pool, u32 size) {
    if (size != sizeof(SequenceChannel) || channelCount >= SEQ_NUM_CHANNELS) abort();
    return &channels[channelCount++];
}
void* AudioHeap_AllocDmaMemory(AudioAllocPool* pool, u32 size) {
    if (size != sizeof(NoteSynthesisBuffers) || bufferCount >= VOICES) abort();
    return &slots[bufferCount++].state;
}
s32 AudioLoad_IsFontLoadComplete(s32 id) { return id == 0 || id == 1; }
s32 AudioLoad_IsSeqLoadComplete(s32 id) { return id == 0; }
void AudioLoad_SetFontLoadStatus(s32 id, s32 status) { if (id) abort(); }
void AudioLoad_SetSeqLoadStatus(s32 id, s32 status) { if (id) abort(); }
void Audio_InvalDCache(void* buf, s32 size) {}
#ifndef Z64_SEQ0
void* AudioHeap_SearchCaches(s32 type, s32 cache, s32 id) { abort(); return NULL; }
void AudioHeap_LoadFilter(s16* filter, s32 lo, s32 hi) { abort(); }
#endif
void AudioLoad_ScriptLoad(s32 type, s32 id, s8* status) { abort(); }
s32 AudioLoad_SlowLoadSample(s32 fontId, s32 id, s8* status) { abort(); return -1; }
s32 AudioLoad_SlowLoadSeq(s32 id, u8* ram, s8* status) { abort(); return -1; }
s32 AudioLoad_SyncInitSeqPlayer(s32 player, s32 id, s32 arg) { abort(); return -1; }
#ifndef Z64_SEQ0
u32 AudioThread_NextRandom(void) { abort(); return 0; }
#endif

#ifndef Z64_SEQ0
#include "modulation.inc"

static void makeProgram(unsigned test) {
    if (test >= BEND) { modulationProgram(test); return; }
    // All jumps have constant in-bounds targets. One counted loop, no recursion.
    unsigned repeat = test == 3 || test >= 5;
    u8 bpm = test == 5 ? 80 : test == 6 ? 160 : 120;
    u8 duration = test == 2 ? 192 : repeat ? 32 : 96;
    u8 gate = test == 1 ? 208 : repeat ? 128 : 0;
    const u8 code[64] = {
        ASEQ_OP_SEQ_VOL, 127, ASEQ_OP_SEQ_TEMPO, bpm, ASEQ_OP_SEQ_INITCHAN, 0, 1,
        ASEQ_OP_SEQ_LDCHAN, 0, 16, ASEQ_OP_DELAY, 0x83, 0, ASEQ_OP_END,
        [16] = ASEQ_OP_CHAN_INSTR, 52, ASEQ_OP_CHAN_NOSHORT, ASEQ_OP_CHAN_LDLAYER, 0, 32,
        // A second layer either rests or plays a fifth above the first.
        ASEQ_OP_CHAN_LDLAYER | 1, 0, 48, ASEQ_OP_DELAY, 0x83, 0, ASEQ_OP_END,
        [32] = ASEQ_OP_LOOP, repeat ? 3 : 1, 39,
        // Always use the two-byte delay encoding, including for short notes.
        0x80, duration, 100, gate, ASEQ_OP_LOOPEND, ASEQ_OP_END,
        [48] = ASEQ_OP_LAYER_LDELAY, 24, 46, 48, 88, 0, ASEQ_OP_END,
    };
    for (unsigned i = 0; i < sizeof(program); ++i) program[i] = code[i];
    if (test != 4) program[50] = ASEQ_OP_END;
}

#endif
void SequenceCompactTrace(void) {
    compactTrace = 1;
    inspectTrace = 0;
#ifdef Z64_SEQ0
    extern void ManagerCompactTrace(void);
    ManagerCompactTrace();
#endif
}

int SequenceGameplay(unsigned profile) {
#ifdef Z64_SEQ0
    extern int ManagerGameplay(unsigned);
    return ManagerGameplay(profile);
#else
    return profile ? -1 : 0;
#endif
}

void SequenceStopAt(unsigned task) {
#ifdef Z64_SEQ0
    extern void ManagerStopAt(unsigned);
    ManagerStopAt(task);
#endif
}

int SequenceFinished(void) {
#ifdef Z64_SEQ0
    extern int ManagerFinished(void);
    return ManagerFinished();
#else
    return 0;
#endif
}

// RDRAM is word-swapped on the little-endian host. Exchange only the
// CPU-owned half-rate ring and the six RSP-owned stereo staging blocks.
int RoomExchange(unsigned char* ram, int upload) {
#ifdef Z64_SEQ0
    SynthesisReverb* bus = &gAudioCtx.synthesisReverbs[1];
    if (bus->downsampleRate == 2) {
        if (upload) {
            unsigned offset = (unsigned)(bus->leftRingBuf - roomRings);
            for (unsigned i = 0; i < 2 * bus->windowSize; i++) {
                u16 sample = roomRings[offset + i];
                unsigned addr = ROOM_BASE + (offset + i) * 2;
                ram[addr ^ 3] = sample >> 8;
                ram[(addr + 1) ^ 3] = sample;
            }
        } else {
            for (unsigned i = 0; i < ROOM_STAGE_BYTES; i++)
                ((u8*)roomStage)[i] = ram[(ROOM_STAGE + i) ^ 2];
        }
        return 1;
    }
#endif
    return 0;
}

void RoomCoefficients(unsigned char* bytes) {
#ifdef Z64_SEQ0
    s16* filter = gAudioCtx.synthesisReverbs[1].filterLeft;
    if (filter) {
        for (unsigned i = 0; i < 8; ++i) {
            bytes[2*i] = (u16)filter[i] >> 8;
            bytes[2*i+1] = (u8)filter[i];
        }
    }
#endif
}

void SequenceSeed(unsigned seed, unsigned stopTask, unsigned room) {
#ifdef Z64_SEQ0
    extern char* getenv(const char*);
    inspectTrace = getenv("Z64_SEQUENCE_INSPECT") != NULL;
    extern void ManagerSeed(u32);
    extern void ManagerStopAt(unsigned);
    extern void ManagerRoom(unsigned id, unsigned echo, s16* rings, s16* history);
    sequenceRate = gAudioSpecs[room >> 10].samplingFrequency;
    roomMode = (room >> 8) & 3;
    if (roomMode) ManagerRoom(room >> 10, room & 127, roomRings, roomHistory);
    SynthesisReverb* bus = &gAudioCtx.synthesisReverbs[1];
    if (roomMode && bus->downsampleRate == 2) {
        bus->unk_0E = 0x8000 / bus->downsampleRate;
        bus->unk_30 = roomResample[0];
        bus->unk_34 = roomResample[1];
        for (unsigned f = 0; f < 2; ++f) {
            for (unsigned t = 0; t < 3; ++t) {
                bus->items[f][t].toDownsampleLeft = roomStage[f][t];
                bus->items[f][t].toDownsampleRight = roomStage[f][t] + DMEM_1CH_SIZE / 2;
            }
        }
    }
    ManagerSeed(seed);
    ManagerStopAt(stopTask);
#endif
}

int SequenceAsset(const VoiceEvent* e, unsigned slot, const unsigned char zone[4]) {
#ifdef Z64_SEQ0
    return loadInstrument(e, slot, zone);
#else
    return -1;
#endif
}

int SequenceStart(const VoiceEvent* e, unsigned test, const short* alternate) {
#ifdef Z64_SEQ0
    if (test < 15 || test > 21 || channelCount) return -1;
    if (test != 21 && (e->looping || e->keyPlusOne || e->envelope ||
        (test < 18 && e->size != 1998) || loadSample(e) != 0)) return -1;
    mode = test - 15;
    if (mode >= 3) {
        requestId = e->stop;
        if (mode == 6) {
            if (!validSet(requestId)) return -1;
        } else if (requestId >= 0x6880 && requestId <= 0x688A) effectIndex = 136 + requestId - 0x6880;
        else if (requestId >= 0x6850 && requestId <= 0x6876) effectIndex = 89 + requestId - 0x6850;
        else return -1;
        playerIndex = SEQ_PLAYER_SFX;
        Audio_ResetSfx();
    }
#else
    if (test > TEMPO || channelCount || e->keyPlusOne != 40 || e->envelope != 3 ||
        !e->looping || !(e->rate >= 0.5f && e->rate < 1.5f)) return -1;
    if (loadSample(e) != 0) return -1;
    ocarina.normalRangeHi = 127;
    ocarina.normalPitchTunedSample = slots[0].tuned;
    ocarina.adsrDecayIndex = e->decayIndex;
    ocarina.envelope = slots[0].points;
    instruments[52] = &ocarina;
    if (test == SWITCH) {
        static Instrument second;
        static EnvelopePoint env[8];
        second = ocarina;
        second.envelope = env;
        second.adsrDecayIndex = alternate[0];
        for (unsigned i = 0; i < 8; ++i) {
            env[i] = (EnvelopePoint){alternate[1 + i*2], alternate[2 + i*2]};
            if (env[i].delay == ADSR_HANG) break;
            if (env[i].delay <= 0 || env[i].arg < 0 || i == 7) return -1;
        }
        instruments[53] = &second;
    }
    font.numInstruments = ARRAY_COUNT(instruments);
    font.instruments = instruments;
    gAudioCtx.soundFontList = &font;
#endif
    gAudioCtx.notes = notes;
    gAudioCtx.numNotes = VOICES;
    gAudioCtx.noteSubsEu = snapshots;
    gAudioCtx.soundOutputMode = SOUND_OUTPUT_STEREO;
    // Match AudioHeap_Init for NTSC, using the nominal AI buffer length.
    unsigned frames = (sequenceRate / REFRESH_RATE_NTSC + 15) & ~15u;
    sequenceTicks = (frames + 16) / 208 + 1;
    unsigned chunk = (frames / sequenceTicks) & ~7u;
    if (frames > ARRAY_COUNT(pcm) / 2 || sequenceTicks > ARRAY_COUNT(snapshots) / VOICES) return -1;
    gAudioCtx.audioBufferParameters = (AudioBufferParameters){
        .ticksPerUpdate = sequenceTicks, .ticksPerUpdateInv = 1.0f / sequenceTicks,
        .ticksPerUpdateScaled = sequenceTicks / 4.0f, .ticksPerUpdateInvScaled = (1.0f / 256) / sequenceTicks,
        .numSequencePlayers = playerIndex + 1, .resampleRate = 32000.0f / sequenceRate,
        .samplesPerTick = chunk, .samplesPerTickMin = chunk - 8, .samplesPerTickMax = chunk + 8,
        .samplesPerFrameTarget = frames, .samplingFrequency = sequenceRate
    };
    gAudioCtx.maxTempo = (s16)(sequenceTicks * 60000.0f / (1000 * REFRESH_RATE_DEVIATION_NTSC / REFRESH_RATE_NTSC));
    for (unsigned i = 0; i < 256; ++i) decayTable[i] = decayStep(i);
    gAudioCtx.adsrDecayTable = decayTable;
    Audio_NoteInitAll();
    Audio_InitNoteFreeList();
    AudioSeq_InitSequencePlayers();
    AudioSeq_InitSequencePlayerChannels(playerIndex);
#ifdef Z64_SEQ0
    initZero();
#else
    makeProgram(test);
#endif
    SequencePlayer* player = &gAudioCtx.seqPlayers[playerIndex];
    player->seqData = player->scriptState.pc = program;
    player->enabled = true;
    return 0;
}

int SequenceUpdate(u8* bytes, unsigned* active) {
    Acmd commands[VOICE_LIST_SIZE / 8 * 3];
    s32 count;
    Acmd* tail = AudioSynth_Update(commands, &count, pcm, gAudioCtx.audioBufferParameters.samplesPerFrameTarget);
    if (gAudioCtx.audioErrorFlags || count != tail - commands) {
        printf("unsupported,Audio error %u or command count mismatch\n", (unsigned)gAudioCtx.audioErrorFlags);
        return 0;
    }
    *active = 0;
    for (unsigned i = 0; i < sequenceTicks * VOICES; ++i) {
        NoteSubEu* n = &snapshots[i];
        if (!n->bitField0.enabled) continue;
        *active |= 1u << (i % VOICES);
#ifdef Z64_SEQ0
        if (mode == 6) {
            unsigned instrument = 128 + waveIndex(n->waveSampleAddr) / 4;
            unsigned zone = 1;
            if (!n->bitField1.isSyntheticWave) {
                for (instrument = 0; instrument < ARRAY_COUNT(byId); ++instrument) {
                    Instrument* inst = byId[instrument];
                    if (!inst) continue;
                    if (n->tunedSample == &inst->normalPitchTunedSample) break;
                    if (n->tunedSample == &inst->lowPitchTunedSample) { zone = 0; break; }
                    if (n->tunedSample == &inst->highPitchTunedSample) { zone = 2; break; }
                }
                if (instrument == ARRAY_COUNT(byId)) {
                    unsigned j = 0;
                    while (j < ARRAY_COUNT(effects) && n->tunedSample != &effects[j].tunedSample) ++j;
                    if (j == ARRAY_COUNT(effects)) {
                        j = 0;
                        while (j < ARRAY_COUNT(drums) && n->tunedSample != &drums[j].tunedSample) ++j;
                        if (j == ARRAY_COUNT(drums)) {
                            printf("unsupported,Unmapped note source\n");
                            return 0;
                        }
                        instrument = 192 + j;
                    } else instrument = 256 + j;
                }
            }
            if (!compactTrace && roomMode) printf("send,%u,%u,%u,%u\n", step - sequenceTicks + i / VOICES, i % VOICES,
                                 (unsigned)n->bitField1.reverbIndex, (unsigned)n->reverbVol);
            if (instrument >= ARRAY_COUNT(seenSources) || zone >= 3) return 0;
            if (!compactTrace || !seenSources[instrument][zone]) {
                seenSources[instrument][zone] = 1;
                printf("source,%u,%u,%u,%u,%u,%u\n", step - sequenceTicks + i / VOICES, i % VOICES, instrument,
                       (unsigned)n->bitField1.hasTwoParts, zone, (unsigned)n->gain);
            }
        }
#endif
        if (!compactTrace) printf("voice,%u,%u,%u,%u,%u\n", step - sequenceTicks + i / VOICES, i % VOICES,
               (unsigned)n->targetVolLeft, (unsigned)n->resamplingRateFixedPoint,
               (unsigned)n->targetVolRight);
    }
    int size = serialize(bytes, commands, tail, *active, 0);
    if (!size) printf("unsupported,%s\n", invalid ? "Unmapped synthesis address" : "Command or sample bounds");
#ifdef Z64_SEQ0
    if (size && mode == 6) {
        extern void ManagerAdvanceRandom(void);
        ManagerAdvanceRandom();
    }
#endif
    return size;
}
