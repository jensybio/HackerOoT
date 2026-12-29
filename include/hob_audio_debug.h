#ifndef HOB_AUDIO_DEBUG_H
#define HOB_AUDIO_DEBUG_H

#include "ultra64.h"

typedef enum HobAudioDebugState {
    HOB_AUDIO_IDLE,
    HOB_AUDIO_RESET,
    HOB_AUDIO_WAIT,
    HOB_AUDIO_READY,
    HOB_AUDIO_RESTORE,
    HOB_AUDIO_RESTORE_WAIT
} HobAudioDebugState;

s32 HobAudioDebug_Begin(u8 spec, u8 natureId);
HobAudioDebugState HobAudioDebug_GetState(void);
s32 HobAudioDebug_IsPlaying(void);
void HobAudioDebug_SetSpec(u8 spec);
void HobAudioDebug_Play(u16 id, u8 echo);
void HobAudioDebug_Stop(void);
void HobAudioDebug_End(void);

#endif
