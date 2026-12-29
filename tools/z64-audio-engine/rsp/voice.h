#ifndef Z64_VOICE_H
#define Z64_VOICE_H
enum {
    ROOM_BASE = 0x7A0000, ROOM_BYTES = (48 + 64) * 64 * 2 * 2,
    ROOM_HISTORY = ROOM_BASE + ROOM_BYTES, ROOM_FILTER = ROOM_HISTORY + 128,
    ROOM_STAGE = ROOM_FILTER + 16, ROOM_BLOCK = 832, ROOM_STAGE_BYTES = 6 * ROOM_BLOCK,
    ROOM_RESAMPLE = ROOM_STAGE + ROOM_STAGE_BYTES, ROOM_RESAMPLE_BYTES = 64,
    VOICE_PCM = 0x6000, VOICE_BOOK = 0x7000, VOICE_STATE = 0x8000, VOICE_LOOP = 0x9000,
    VOICE_WAVE = 0xD000, VOICE_FILTER = 0xB000, VOICE_HISTORY = 0xC000, VOICE_TAP = 0xA000, VOICE_DATA = 0x10000, VOICE_STRIDE = 0xA0000,
    VOICE_LIMIT = VOICE_STRIDE - 64, VOICE_LIST_SIZE = 4096, VOICES = 8, ASSET_SLOTS = 12, WAVE_BYTES = 8 * 512
};
typedef struct {
    unsigned tick;
    int bend;
    unsigned depth, rate, ramp;
} Control;
typedef struct {
    unsigned id, range, delay, target, time, count;
    Control controls[16];
} Expression;
typedef struct {
    unsigned id, pitch, pan, left, right;
    float base, bend, vibrato, glide, velocity;
} VoiceTrace;
typedef struct {
    unsigned start, stop, size, predictors, end, pan;
    float rate, volume;
    unsigned loopStart, looping, envelope, decay;
    unsigned keyPlusOne, decayIndex;
    short points[8][2];
} VoiceEvent;
#ifdef __cplusplus
extern "C" {
#endif
int RoomExchange(unsigned char* ram, int upload);
void RoomCoefficients(unsigned char* bytes);
void SequenceSeed(unsigned seed, unsigned stopTask, unsigned room);
int SequenceFinished(void);
void SequenceCompactTrace(void);
void SequenceStopAt(unsigned task);
int SequenceGameplay(unsigned profile);
void WaveBank(unsigned char* dest);
int SequenceAsset(const VoiceEvent* event, unsigned slot, const unsigned char zone[4]);
int SequenceStart(const VoiceEvent* event, unsigned test, const short* alternate);
int SequenceUpdate(unsigned char* bytes, unsigned* active);
int VoiceStart(const VoiceEvent* event, const Expression* expression);
extern VoiceTrace voiceTrace[VOICES];
int VoiceTick(unsigned char* bytes, unsigned frames, unsigned tick, unsigned* active, int tap);
#ifdef __cplusplus
}
#endif
#endif
