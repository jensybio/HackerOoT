#ifndef HOB_DEBUG_H
#define HOB_DEBUG_H

#include "libu64/gfxprint.h"

typedef enum {
    HOB_DEBUG_NONE,
    HOB_DEBUG_MENU,
    HOB_DEBUG_FREE_FLIGHT,
    HOB_DEBUG_ANIMATION,
    HOB_DEBUG_MUSIC
} HobDebugMode;

extern HobDebugMode gHobDebugMode;

void HobDebug_Draw(GfxPrint* printer);

u8 HobDebug_GetChannelMixVolume(s32 songIndex, s32 channelIndex);

#endif