#ifndef Z64_VOICE_H
#define Z64_VOICE_H
enum {
    VOICE_PCM = 0x6000, VOICE_BOOK = 0x7000, VOICE_STATE = 0x7200,
    VOICE_DATA = 0x10000, VOICE_LIMIT = 1024 * 1024, VOICE_LIST_SIZE = 2048
};
#ifdef __cplusplus
extern "C" {
#endif
int VoiceStart(unsigned bytes, unsigned predictors, unsigned end, float rate, float volume, unsigned pan);
int VoiceTick(unsigned char* bytes, unsigned frames, int* finished);
#ifdef __cplusplus
}
#endif
#endif
