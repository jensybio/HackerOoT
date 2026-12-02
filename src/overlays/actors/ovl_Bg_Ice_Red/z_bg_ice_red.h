#ifndef Z_BG_ICE_RED_H
#define Z_BG_ICE_RED_H

#include "actor.h"
#include "bgcheck.h"

typedef struct BgIceRed {
    DynaPolyActor dyna;
    CollisionHeader collision;
    SurfaceType surfaces[2];
    ColliderCylinder flameCollider;
    s16 alpha;
    u8 state;
    u8 resetPending;
    u8 resetTimer;
} BgIceRed;

#endif
