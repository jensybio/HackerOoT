#ifndef Z_MAGIC_WIND_H
#define Z_MAGIC_WIND_H

#include "ultra64.h"
#include "actor.h"
#include "curve.h"

struct MagicWind;

typedef void (*MagicWindFunc)(struct MagicWind* this, struct PlayState* play);

typedef enum {
    MAGIC_WIND_GROW = 0,
    MAGIC_WIND_SHRINK = 1,
    MAGIC_WIND_ROOM_RESET = 2,
    MAGIC_WIND_COATING = 3,
    MAGIC_WIND_LINK_RESET = 4
} MagicWindMode;

typedef struct MagicWind {
    /* 0x0000 */ Actor actor;
    /* 0x014C */ SkelCurve skelCurve;
    /* 0x016C */ s16 timer;
    /* 0x0170 */ MagicWindFunc actionFunc;
    /* 0x0174 */ Vec3f resetHome;
    /* 0x0180 */ f32 resetSpeed;
    /* 0x0184 */ s16 resetYaw;
    /* 0x0186 */ u8 resetAge;
    /* 0x0188 */ u32 resetStartFrame;
    /* 0x018C */ f32 windVolume;
} MagicWind; // size = 0x0190

#endif
