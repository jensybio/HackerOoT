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
} BgIceGeneric; // size = 0x0174

#endif
