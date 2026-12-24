#ifndef Z_BG_ICE_GENERIC_H
#define Z_BG_ICE_GENERIC_H

#include "ultra64.h"
#include "actor.h"

#define ICE_BLOCK_HALF_WIDTH 60.0f
#define ICE_BLOCK_HEIGHT 60.0f
#define ICE_BLOCK_PARAM_TALL 0x0001

struct BgIceGeneric;

typedef void (*BgIceGenericActionFunc) (struct BgIceGeneric*, struct PlayState*);

typedef s32 (*BgIceGenericCanResetFunc)(struct BgIceGeneric*, struct PlayState*);
typedef s32 (*BgIceGenericRequestResetFunc)(struct BgIceGeneric*, struct PlayState*);

typedef struct BgIceGeneric {
    /* 0x0000 */ DynaPolyActor dyna;
    /* 0x0164 */ BgIceGenericActionFunc actionFunc;
    /* 0x0168 */ Vec3f targetPos;
    /* 0x0174 */ struct BgIceGeneric* blockBelow;
    /* 0x0178 */ u32 lastMotionFrame;
    /* 0x017C */ u8 resetOrbActive;
    /* 0x017D */ u8 resetSinkTimer;
    /* 0x017E */ u8 stopReason;
    /* 0x0180 */ Vec3f resetOrbStart;
    /* 0x018C */ f32 resetOrbTravelDistance;
    /* 0x0190 */ f32 resetOrbTravelRatio;
    /* 0x0194 */ BgIceGenericCanResetFunc canReset;
    /* 0x0198 */ BgIceGenericRequestResetFunc requestReset;
    /* 0x019C */ f32 height;
    /* 0x01A0 */ f32 slideOrigin; // Signed coordinate along the push axis
} BgIceGeneric; // size = 0x01A4

#endif
