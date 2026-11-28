#ifndef Z_EN_PLAQUE_H
#define Z_EN_PLAQUE_H

#include "ultra64.h"
#include "actor.h"
#include "play_state.h"

struct En_Plaque;

typedef void (*En_PlaqueActionFunc)(struct En_Plaque*, PlayState*);

typedef struct En_Plaque {
    Actor actor;
    En_PlaqueActionFunc actionFunc;
} En_Plaque;

#endif
