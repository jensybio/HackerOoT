#ifndef Z_BG_ICE_GENERIC_H
#define Z_BG_ICE_GENERIC_H

#include "ultra64.h"
#include "actor.h"

struct BgIceGeneric;

typedef void (*BgIceGenericActionFunc) (struct BgIceGeneric*, struct PlayState*);

typedef struct BgIceGeneric {
    /* 0x0000 */ DynaPolyActor dyna;
    /* 0x0164 */ BgIceGenericActionFunc actionFunc;
    /* 0x0168 */ Vec3f targetPos;
    /* 0x0174 */ struct BgIceGeneric* blockBelow;
    /* 0x0178 */ u32 lastMotionFrame;
    /* 0x017C */ u8 resetOrbActive;
} BgIceGeneric; // size = 0x0180

#endif
