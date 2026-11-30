#ifndef Z_EN_ZORABAN_GIRL_H
#define Z_EN_ZORABAN_GIRL_H

#include "ultra64.h"
#include "actor.h"

#define ZORABAN_GIRL_LIMB_COUNT 24

typedef struct EnZorabanGirl {
    Actor actor;
    SkelAnime skelAnime;

    Vec3s jointTable[ZORABAN_GIRL_LIMB_COUNT];
    Vec3s morphTable[ZORABAN_GIRL_LIMB_COUNT];

    ColliderCylinder collider;

    s16 eyeIndex;
    s16 blinkTimer;
    s16 blinkPhase;
    // Head tracking.
    NpcInteractInfo interactInfo;
} EnZorabanGirl;

#endif