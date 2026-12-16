#ifndef HOB_DEBUG_H
#define HOB_DEBUG_H

#include "libu64/gfxprint.h"

typedef enum {
    HOB_DEBUG_NONE,
    HOB_DEBUG_MENU,
    HOB_DEBUG_FREE_FLIGHT,
    HOB_DEBUG_ANIMATION,
    HOB_DEBUG_MUSIC,
    HOB_DEBUG_RESET_AESTHETICS
} HobDebugMode;

typedef enum {
    HOB_RESET_ORIGINAL,
    HOB_RESET_CYLINDER,
    HOB_RESET_COATING,
    HOB_RESET_ORB,
    HOB_RESET_ORB_VORTEX,
    HOB_RESET_ORB_COATING,
    HOB_RESET_AESTHETICS_COUNT
} HobResetAesthetics;

extern HobDebugMode gHobDebugMode;
extern HobResetAesthetics gHobResetAesthetics;

void HobRoomReset_NotifyAccepted(void);

void HobDebug_Draw(GfxPrint* printer);

u8 HobDebug_GetChannelMixVolume(s32 songIndex, s32 channelIndex);

#endif