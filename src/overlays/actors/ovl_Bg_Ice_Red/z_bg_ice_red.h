#ifndef Z_BG_ICE_RED_H
#define Z_BG_ICE_RED_H

#include "actor.h"
#include "bgcheck.h"

typedef enum {
    RED_ICE_SOLID,
    RED_ICE_MELTING,
    RED_ICE_MELTED,
    RED_ICE_RISING
} BgIceRedState;

typedef struct BgIceRed {
    DynaPolyActor dyna;
    CollisionHeader collision;
    SurfaceType surfaces[2];
    ColliderCylinder flameCollider;
    s16 alpha;
    u8 state;
    u8 resetPending;
    u8 resetTimer;
    u8 resetOrbActive;
} BgIceRed;

#endif
