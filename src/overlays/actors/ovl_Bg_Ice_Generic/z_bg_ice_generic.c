/*
 * File: z_bg_ice_generic.c
 * Overlay: ovl_Bg_Ice_Generic
 * Description: Pushable ice block (Ice Cavern)
 */

#include "z_bg_ice_generic.h"

#include "libc64/qrand.h"
#include "ichain.h"
#include "rand.h"
#include "sfx.h"
#include "z_lib.h"
#include "effect.h"
#include "play_state.h"
#include "player.h"
#include "controller.h"
#include "hob_debug.h"
#include "zelda_arena.h"
#include "hob_reset.h"
#include "overlays/actors/ovl_Magic_Wind/z_magic_wind.h"
#include "gfx.h"
#include "gfx_setupdl.h"
#include "sys_matrix.h"

#include "assets/objects/gameplay_keep/gameplay_keep.h"

#include "assets/objects/object_ice_objects/object_ice_objects.h"

#define FLAGS ACTOR_FLAG_UPDATE_CULLING_DISABLED
#define ICE_BLOCK_LOW_RAY_HEIGHT 5.0f
#define ICE_BLOCK_HIGH_RAY_HEIGHT 30.0f
#define ICE_BLOCK_RAY_OFFSET 50.0f
#define ICE_BLOCK_MAX_SLIDE_DISTANCE 3000.0f
#define ICE_BLOCK_GRID_SIZE 120.0f
#define ICE_BLOCK_GROUND_TOLERANCE 1.0f
#define ICE_BLOCK_FALL_ACCELERATION 1.0f
#define ICE_BLOCK_STACK_TOLERANCE 1.0f
#define ICE_BLOCK_RESET_DEPTH HOB_RESET_SINK_DEPTH
#define ICE_BLOCK_RESPAWN_SPEED(block) ((block)->height / HOB_RESET_RISE_FRAMES)
#define ICE_BLOCK_ORB_OFFSET(block) (HOB_RESET_ORB_Y_OFFSET + ((block)->height - ICE_BLOCK_HEIGHT))
#define ICE_BLOCK_ORB_TRAVEL_SPEED 20.0f
#define ICE_BLOCK_ORB_TRAVEL_MIN_STEP 0.05f
#define ICE_BLOCK_ORB_ARC_FACTOR 0.2f

typedef enum BgIceGenericStopReason {
    ICE_BLOCK_STOP_NONE,
    ICE_BLOCK_STOP_COLLISION,
    ICE_BLOCK_STOP_ROUGH,
    ICE_BLOCK_STOP_DROP,
    ICE_BLOCK_STOP_BLOCKED_DROP
} BgIceGenericStopReason;

typedef struct BgIceGenericSupport {
    f32 floorY;
    CollisionPoly* poly;
    s32 bgId;
    s32 hasFloor;
    s32 grounded;
} BgIceGenericSupport;

void BgIceGeneric_Init(Actor* thisx, PlayState* play);
void BgIceGeneric_Destroy(Actor* thisx, PlayState* play);
void BgIceGeneric_Update(Actor* thisx, PlayState* play);
void BgIceGeneric_Draw(Actor* thisx, PlayState* play);
void BgIceGeneric_Idle(BgIceGeneric* this, PlayState* play);
void BgIceGeneric_Slide(BgIceGeneric* this, PlayState* play);
void BgIceGeneric_Follow(BgIceGeneric* this, PlayState* play);
static void BgIceGeneric_WaitForSupportLoss(BgIceGeneric* this, PlayState* play);
void BgIceGeneric_Fall(BgIceGeneric* this, PlayState* play);
static s32 BgIceGeneric_CanReset(BgIceGeneric* this, PlayState* play);
static s32 BgIceGeneric_RequestReset(BgIceGeneric* this, PlayState* play);
static void BgIceGeneric_ResetSink(BgIceGeneric* this, PlayState* play);
void BgIceGeneric_ResetRise(BgIceGeneric* this, PlayState* play);
void BgIceGeneric_Stuck(BgIceGeneric* this, PlayState* play);
void BgIceGeneric_PressSwitchBelow(BgIceGeneric* this, PlayState* play);

// Debug room rewind. The first ice update samples the whole room before
// Slide/Fall can recursively move followers. Only store pre-step poses:
// the completed move is already visible when playback starts.
#define ICE_REWIND_STEPS 200

typedef struct IceRewindTrack {
    BgIceGeneric* block;
    Vec3f pos[ICE_REWIND_STEPS];
} IceRewindTrack;

typedef enum IceRewindMode {
    ICE_REWIND_EMPTY,
    ICE_REWIND_RECORD,
    ICE_REWIND_READY,
    ICE_REWIND_PLAY
} IceRewindMode;

static IceRewindTrack* sRewindTracks;
static IceRewindMode sRewindMode;
static s32 sRewindRoom;
static s32 sRewindCount;
static s32 sRewindSteps;
static u32 sRewindFrame;

static void BgIceGeneric_ClearRewind(void) {
    if (sRewindTracks != NULL) {
        ZELDA_ARENA_FREE(sRewindTracks, __FILE__, __LINE__);
        sRewindTracks = NULL;
    }
    sRewindMode = ICE_REWIND_EMPTY;
    sRewindSteps = 0;
    sRewindCount = 0;
}

static s32 BgIceGeneric_InRewindRoom(Actor* actor) {
    return (actor->id == ACTOR_BG_ICE_GENERIC) && (actor->room == sRewindRoom) &&
           (actor->update != NULL) && (actor->init == NULL);
}

// A valid push starts a move. Overlapping pushes form one recording until
// the whole room is idle. After overflow, wait for a fresh idle start.
static void BgIceGeneric_BeginRewindLog(PlayState* play) {
    Actor* head = play->actorCtx.actorLists[ACTORCAT_PROP].head;
    Actor* actor;
    s32 count = 0;
    s32 i = 0;

    if (sRewindMode == ICE_REWIND_RECORD) {
        return;
    }
    sRewindRoom = play->roomCtx.curRoom.num;
    for (actor = head; actor != NULL; actor = actor->next) {
        if (BgIceGeneric_InRewindRoom(actor)) {
            if (((BgIceGeneric*)actor)->actionFunc != BgIceGeneric_Idle) {
                BgIceGeneric_ClearRewind();
                return;
            }
            count++;
        }
    }

    if (count != sRewindCount) {
        BgIceGeneric_ClearRewind();
        if (count == 0) {
            return;
        }
        sRewindTracks = ZELDA_ARENA_MALLOC(count * sizeof(IceRewindTrack), __FILE__, __LINE__);
        if (sRewindTracks == NULL) {
            return;
        }
        sRewindCount = count;
    }

    for (actor = head; actor != NULL; actor = actor->next) {
        if (BgIceGeneric_InRewindRoom(actor)) {
            sRewindTracks[i++].block = (BgIceGeneric*)actor;
        }
    }
    sRewindMode = ICE_REWIND_RECORD;
    sRewindSteps = 0;
    sRewindFrame = play->gameplayFrames;
}

static void BgIceGeneric_TickRewind(PlayState* play) {
    Input* input = &play->state.input[0];
    Actor* actor;
    BgIceGeneric* block;
    s32 idle = true;
    s32 i = 0;

    sRewindFrame = play->gameplayFrames;
    if ((sRewindRoom != play->roomCtx.curRoom.num) ||
        ((sRewindMode == ICE_REWIND_PLAY) && (sRewindSteps == 0))) {
        BgIceGeneric_ClearRewind();
        return;
    }

    if ((sRewindMode == ICE_REWIND_READY) && !(input->press.button & BTN_DLEFT)) {
        return;
    }

    // Validate live actors before dereferencing any recorded pointer.
    for (actor = play->actorCtx.actorLists[ACTORCAT_PROP].head; actor != NULL; actor = actor->next) {
        if (!BgIceGeneric_InRewindRoom(actor)) {
            continue;
        }
        block = (BgIceGeneric*)actor;
        if ((i >= sRewindCount) || (sRewindTracks[i].block != block) ||
            (block->actionFunc == BgIceGeneric_ResetSink) || (block->actionFunc == BgIceGeneric_ResetRise)) {
            BgIceGeneric_ClearRewind();
            return;
        }
        if (block->actionFunc != BgIceGeneric_Idle) {
            idle = false;
        }
        i++;
    }
    if (i != sRewindCount) {
        BgIceGeneric_ClearRewind();
        return;
    }

    if (sRewindMode == ICE_REWIND_RECORD) {
        if (!idle) {
            if (sRewindSteps == ICE_REWIND_STEPS) {
                BgIceGeneric_ClearRewind();
                return;
            }
            for (i = 0; i < sRewindCount; i++) {
                sRewindTracks[i].pos[sRewindSteps] = sRewindTracks[i].block->dyna.actor.world.pos;
            }
            sRewindSteps++;
            return;
        }
        sRewindMode = ICE_REWIND_READY;
    }

    if (sRewindMode == ICE_REWIND_READY) {
        if (!idle || (sRewindSteps == 0) || HobRoomReset_IsRequested(play) ||
            (gHobDebugMode != HOB_DEBUG_NONE) || Player_InCsMode(play) ||
            !(input->cur.button & BTN_L) || !(input->press.button & BTN_DLEFT)) {
            return;
        }
        sRewindMode = ICE_REWIND_PLAY;
    }

    // Keep PLAY active through the entire last actor pass.
    sRewindSteps--;
}

static s32 BgIceGeneric_UpdateRewind(BgIceGeneric* this, PlayState* play) {
    Actor* actor = &this->dyna.actor;
    s32 i;

    if (sRewindMode == ICE_REWIND_EMPTY) {
        return false;
    }
    if (sRewindFrame != play->gameplayFrames) {
        BgIceGeneric_TickRewind(play);
    }
    if ((sRewindMode != ICE_REWIND_PLAY) || (actor->room != sRewindRoom)) {
        return false;
    }

    for (i = 0; i < sRewindCount; i++) {
        if (sRewindTracks[i].block == this) {
            actor->world.pos = sRewindTracks[i].pos[sRewindSteps];
            actor->speed = 0.0f;
            actor->velocity.y = 0.0f;
            actor->params = 0;
            this->targetPos = actor->world.pos;
            this->blockBelow = NULL;
            this->stopReason = ICE_BLOCK_STOP_NONE;
            this->lastMotionFrame = play->gameplayFrames;
            if (this->dyna.unk_150 != 0.0f) {
                GET_PLAYER(play)->stateFlags2 &= ~PLAYER_STATE2_4;
                this->dyna.unk_150 = 0.0f;
            }
            BgIceGeneric_PressSwitchBelow(this, play);
            return true;
        }
    }
    return false;
}

static Color_RGBA8 sWhite = { 250, 250, 250, 255 };
static Color_RGBA8 sGray = { 180, 180, 180, 255 };
static Vec3f sZeroVec = { 0.0f, 0.0f, 0.0f };

ActorProfile Bg_Ice_Generic_Profile = {
    /**/ ACTOR_BG_ICE_GENERIC,
    /**/ ACTORCAT_PROP,
    /**/ FLAGS,
    /**/ OBJECT_ICE_OBJECTS,
    /**/ sizeof(BgIceGeneric),
    /**/ BgIceGeneric_Init,
    /**/ BgIceGeneric_Destroy,
    /**/ BgIceGeneric_Update,
    /**/ BgIceGeneric_Draw,
};

static InitChainEntry sInitChain[] = {
    ICHAIN_VEC3F_DIV1000(scale, 100, ICHAIN_STOP),
};

void BgIceGeneric_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    BgIceGeneric* this = (BgIceGeneric*)thisx;
    CollisionHeader* colHeader = NULL;

    Actor_ProcessInitChain(&this->dyna.actor, sInitChain);
    // Capture the spawn flag before params becomes the runtime movement flag.
    this->stopReason = ICE_BLOCK_STOP_NONE;
    this->slideOrigin = 0.0f;
    this->height = ICE_BLOCK_HEIGHT;
    if (thisx->params & ICE_BLOCK_PARAM_TALL) {
        this->height *= 2.0f;
        thisx->scale.y *= 2.0f;
    }
    DynaPolyActor_Init(&this->dyna, 0);
    CollisionHeader_GetVirtual(&object_ice_objects_Col_0003F0, &colHeader);
    Math_Vec3f_Copy(&this->targetPos, &this->dyna.actor.home.pos);
    this->actionFunc = BgIceGeneric_Idle;

    this->blockBelow = NULL; // NEW
    this->lastMotionFrame = play->gameplayFrames - 1;
    this->resetOrbActive = false;
    this->resetSinkTimer = 0;
    this->resetOrbStart = sZeroVec;
    this->resetOrbTravelDistance = 0.0f;
    this->resetOrbTravelRatio = 0.0f;
    this->canReset = BgIceGeneric_CanReset;
    this->requestReset = BgIceGeneric_RequestReset;

    this->dyna.bgId = DynaPoly_SetBgActor(play, &play->colCtx.dyna, &this->dyna.actor, colHeader);
    this->dyna.actor.params = 0;
}

static void BgIceGeneric_RemoveCoating(Actor* thisx) {
    Actor* child = thisx->child;

    if ((child != NULL) && (child->id == ACTOR_MAGIC_WIND) && (child->params == MAGIC_WIND_COATING) &&
        (child->parent == thisx)) {
        thisx->child = NULL;
        child->parent = NULL;
        Actor_Kill(child);
    }
}

void BgIceGeneric_Destroy(Actor* thisx, PlayState* play) {
    s32 pad;
    BgIceGeneric* this = (BgIceGeneric*)thisx;

    if ((sRewindMode != ICE_REWIND_EMPTY) && (thisx->room == sRewindRoom)) {
        BgIceGeneric_ClearRewind();
    }
    BgIceGeneric_RemoveCoating(thisx);
    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, this->dyna.bgId);
}

static s16 sXStarts[] = {
    -1060, -1200, -1240, -1387, -1580, -1680, -1780,
};
static s16 sZStarts[] = {
    -580, -660, -780, -820, -860, -900, -1087,
};
static s16 sZStops[7][2] = {
    { -580, -1087 }, { -780, -1260 }, { -340, -820 }, { -260, -1260 }, { -340, -860 }, { -660, -1260 }, { -340, -740 },
};
static s16 sXStops[7][2] = {
    { -860, -1580 },  { -1240, -1780 }, { -860, -1680 }, { -860, -1680 },
    { -1387, -1680 }, { -860, -1200 },  { -860, -1800 },
};

/*
 * Checks which of the eight possible x and z positions the block is at,
 * defaulting to the maximum x wall or minimum z wall. Each x and z position
 * has only one possible wall or pit on each side of it.
 */

static void BgIceGeneric_GetSlideDirection(
    BgIceGeneric* this, f32* dirX, f32* dirZ) {

    *dirX = 0.0f;
    *dirZ = 0.0f;

    switch (this->dyna.unk_158) {
        case 0:
            *dirZ = 1.0f;
            break;

        case -0x8000:
            *dirZ = -1.0f;
            break;

        case 0x4000:
            *dirX = 1.0f;
            break;

        case -0x4000:
            *dirX = -1.0f;
            break;
    }
}

static f32 BgIceGeneric_GetHorizontalStopDistanceLimited(BgIceGeneric* this, PlayState* play, f32 dirX,
                                                        f32 dirZ, f32 maxDistance, s32 checkFullHeight,
                                                        s32* hitObstacle) {
    Actor* thisx = &this->dyna.actor;
    Vec3f rayStart;
    Vec3f rayEnd;
    Vec3f hitPos;
    CollisionPoly* hitPoly;
    s32 bgId;
    f32 sideX;
    f32 sideZ;
    f32 nearestHitDistance = maxDistance;
    f32 hitDistance;
    f32 stopDistance;
    f32 offsets[] = {
        -50.0f,
        -25.0f,
        0.0f,
        25.0f,
        50.0f,
    };
    f32 rayHeights[] = {
        ICE_BLOCK_LOW_RAY_HEIGHT,
        ICE_BLOCK_HIGH_RAY_HEIGHT,
        ICE_BLOCK_HEIGHT - ICE_BLOCK_LOW_RAY_HEIGHT,
        // Check the upper half even during target planning, before a slide starts.
        ICE_BLOCK_HEIGHT + ICE_BLOCK_LOW_RAY_HEIGHT,
        ICE_BLOCK_HEIGHT + ICE_BLOCK_HIGH_RAY_HEIGHT,
        2.0f * ICE_BLOCK_HEIGHT - ICE_BLOCK_LOW_RAY_HEIGHT,
    };
    s32 rayHeightCount = (this->height > ICE_BLOCK_HEIGHT) ? 6 : (checkFullHeight ? 3 : 2);
    s32 i;
    s32 j;
    if (hitObstacle != NULL) {
        *hitObstacle = false;
    }
    sideX = dirZ;
    sideZ = -dirX;

    for (j = 0; j < rayHeightCount; j++) {
        for (i = 0; i < (s32)(sizeof(offsets) / sizeof(offsets[0])); i++) {
            rayStart.x = thisx->world.pos.x + (sideX * offsets[i]);
            rayStart.y = thisx->world.pos.y + rayHeights[j];
            rayStart.z = thisx->world.pos.z + (sideZ * offsets[i]);

            rayEnd.x = rayStart.x + (dirX * maxDistance);
            rayEnd.y = rayStart.y;
            rayEnd.z = rayStart.z + (dirZ * maxDistance);

            if (BgCheck_EntityLineTest3(
                    &play->colCtx,
                    &rayStart,
                    &rayEnd,
                    &hitPos,
                    &hitPoly,
                    true,
                    false,
                    false,
                    true,
                    &bgId,
                    thisx,
                    0.0f)) {

                hitDistance =
                    ((hitPos.x - thisx->world.pos.x) * dirX) +
                    ((hitPos.z - thisx->world.pos.z) * dirZ);

                if ((hitDistance > 0.0f) &&
                    (hitDistance <= nearestHitDistance)) {
                    if (hitObstacle != NULL) {
                        *hitObstacle = true;
                    }
                    nearestHitDistance = hitDistance;
                }
            }
        }
    }

    // The collision ray finds the wall surface.
    // Stop the block's CENTER 60 units before that surface.
    stopDistance = nearestHitDistance - ICE_BLOCK_HALF_WIDTH;

    if (stopDistance < 0.0f) {
        stopDistance = 0.0f; 
    }
    return stopDistance;
}

static f32 BgIceGeneric_GetHorizontalStopDistance(BgIceGeneric* this, PlayState* play, f32 dirX, f32 dirZ,
                                                   s32* hitObstacle) {
    return BgIceGeneric_GetHorizontalStopDistanceLimited(this, play, dirX, dirZ,
                                                        ICE_BLOCK_MAX_SLIDE_DISTANCE, false, hitObstacle);
}

// Sweep the leading bottom edge along the actual frame displacement. A ray
// through the top corner counts as a wall. Extend the endpoint slightly:
// CollisionPoly_LineVsPoly rejects a segment ending exactly on the plane.
static f32 BgIceGeneric_SweepEdge(BgIceGeneric* this, PlayState* play, f32 dirX, f32 dirZ, f32 distance) {
    Actor* actor = &this->dyna.actor;
    Vec3f start;
    Vec3f end;
    Vec3f hit;
    CollisionPoly* poly;
    s32 bgId;
    s32 i;
    f32 travel = distance + 0.05f;
    f32 drop = (actor->velocity.y + ICE_BLOCK_FALL_ACCELERATION) * travel / actor->speed;
    f32 along;

    for (i = -2; i <= 2; i++) {
        start.x = actor->world.pos.x + dirX * ICE_BLOCK_HALF_WIDTH + dirZ * i * 29.5f;
        start.z = actor->world.pos.z + dirZ * ICE_BLOCK_HALF_WIDTH - dirX * i * 29.5f;
        start.y = actor->world.pos.y - 0.01f;
        end.x = start.x + dirX * travel;
        end.z = start.z + dirZ * travel;
        end.y = start.y - drop;
        if (BgCheck_EntityLineTest3(&play->colCtx, &start, &end, &hit, &poly, true, false, false,
                                    true, &bgId, actor, 0.0f)) {
            along = (hit.x - start.x) * dirX + (hit.z - start.z) * dirZ;
            if ((along >= 0.0f) && (along <= distance + 0.001f)) {
                distance = along;
                actor->speed = 0.0f;
            }
        }
    }
    return distance;
}

// Move at the current speed without accelerating or changing vertical velocity.
static void BgIceGeneric_StepHorizontal(BgIceGeneric* this, PlayState* play) {
    Actor* thisx = &this->dyna.actor;
    f32 dirX;
    f32 dirZ;
    f32 distance;
    f32 stopDistance;

    if (thisx->speed <= 0.0f) {
        return;
    }

    BgIceGeneric_GetSlideDirection(this, &dirX, &dirZ);
    if ((dirX == 0.0f) && (dirZ == 0.0f)) {
        thisx->speed = 0.0f;
        return;
    }

    distance = thisx->speed;
    // Cast slightly beyond this step so a miss is not mistaken for a wall.
    stopDistance = BgIceGeneric_GetHorizontalStopDistanceLimited(
        this, play, dirX, dirZ, distance + ICE_BLOCK_HALF_WIDTH + 1.0f, true, NULL);

    if (this->actionFunc == BgIceGeneric_Fall) {
        distance = BgIceGeneric_SweepEdge(this, play, dirX, dirZ, distance);
    }
    if (stopDistance <= distance) {
        distance = stopDistance;
        thisx->speed = 0.0f;
    }

    thisx->world.pos.x += dirX * distance;
    thisx->world.pos.z += dirZ * distance;
}

// A switch is a sensor. Read the tile underneath it so a switch on ice
// doesn't brake a passing block. Ice blocks filling sockets stay slippery.
static s32 BgIceGeneric_IsRough(PlayState* play, Vec3f* pos, CollisionPoly* poly, s32 bgId, f32 blockY) {
    DynaPolyActor* floorActor;
    f32 floorY;

    if (bgId != BGCHECK_SCENE) {
        floorActor = DynaPoly_GetActor(&play->colCtx, bgId);
        if ((floorActor != NULL) && (floorActor->actor.id == ACTOR_OBJ_SWITCH)) {
            floorY = BgCheck_EntityRaycastDown6(&play->colCtx, &poly, &bgId, &floorActor->actor, pos, 0.0f);
            if ((floorY <= BGCHECK_Y_MIN) || (floorY < blockY - ICE_BLOCK_GROUND_TOLERANCE)) {
                return false;
            }
            floorActor = (bgId == BGCHECK_SCENE) ? NULL : DynaPoly_GetActor(&play->colCtx, bgId);
        }
        if ((floorActor != NULL) && (floorActor->actor.id == ACTOR_BG_ICE_GENERIC)) {
            return false;
        }
    }

    return (poly != NULL) && (SurfaceType_GetFloorType(&play->colCtx, poly, bgId) != FLOOR_TYPE_5);
}

// pos is the bottom of the block. A lower floor is a landing candidate, not support.
static void BgIceGeneric_QuerySupport(BgIceGeneric* this, PlayState* play, Vec3f* pos,
                                      BgIceGenericSupport* support) {
    Vec3f rayPos = *pos;

    rayPos.y += 20.0f;
    support->poly = NULL;
    support->bgId = BGCHECK_SCENE;
    support->floorY = BgCheck_EntityRaycastDown6(&play->colCtx, &support->poly, &support->bgId,
                                                &this->dyna.actor, &rayPos, 0.0f);
    support->hasFloor = support->floorY > BGCHECK_Y_MIN;
    support->grounded = support->hasFloor && (support->floorY >= pos->y - ICE_BLOCK_GROUND_TOLERANCE) &&
                        (support->floorY <= pos->y + ICE_BLOCK_GROUND_TOLERANCE);
}

// Only probe corners if the center loses support. Stay inside the footprint so
// the two rims of a one-tile socket cannot hold the block up by edge contact.
static s32 BgIceGeneric_HasCornerSupport(BgIceGeneric* this, PlayState* play, Vec3f* pos) {
    BgIceGenericSupport corner;
    Vec3f probe = *pos;
    f32 inset = ICE_BLOCK_HALF_WIDTH - 2.0f;
    s32 i;

    for (i = 0; i < 4; i++) {
        probe.x = pos->x + ((i & 1) ? inset : -inset);
        probe.z = pos->z + ((i & 2) ? inset : -inset);
        BgIceGeneric_QuerySupport(this, play, &probe, &corner);
        if (corner.grounded) {
            return true;
        }
    }
    return false;
}

// Keep the phase of the original push even after an off-center landing.
static f32 BgIceGeneric_AxisPosition(Vec3f* pos, f32 dirX, f32 dirZ) {
    return pos->x * dirX + pos->z * dirZ;
}

// A floor flush with the bottom is invisible to the normal wall rays.
// Probe just past the leading edge before taking the first airborne step.
static s32 BgIceGeneric_HasSocketRim(BgIceGeneric* this, PlayState* play) {
    BgIceGenericSupport support;
    Vec3f pos = this->dyna.actor.world.pos;
    f32 dirX;
    f32 dirZ;
    s32 i;

    BgIceGeneric_GetSlideDirection(this, &dirX, &dirZ);
    for (i = -1; i <= 1; i++) {
        pos.x = this->dyna.actor.world.pos.x + dirX * (ICE_BLOCK_HALF_WIDTH + 2.0f) +
                dirZ * i * ICE_BLOCK_RAY_OFFSET;
        pos.z = this->dyna.actor.world.pos.z + dirZ * (ICE_BLOCK_HALF_WIDTH + 2.0f) -
                dirX * i * ICE_BLOCK_RAY_OFFSET;
        BgIceGeneric_QuerySupport(this, play, &pos, &support);
        if (support.grounded) {
            return true;
        }
    }
    return false;
}

// A landing can put us on a terrace offset from the original push grid.
// Cast back from the unsupported trailing edge to the last supported sample.
// The closest outward wall is the last strip of support to disappear.
static f32 BgIceGeneric_RefineDrop(BgIceGeneric* this, PlayState* play, Vec3f* pos, f32 dirX, f32 dirZ,
                                   f32 span) {
    Vec3f start;
    Vec3f end;
    Vec3f hit;
    CollisionPoly* poly;
    s32 bgId;
    s32 i;
    f32 back;
    f32 nearest = span;

    for (i = -1; i <= 1; i++) {
        start.x = pos->x - dirX * ICE_BLOCK_HALF_WIDTH + dirZ * i * 59.0f;
        start.z = pos->z - dirZ * ICE_BLOCK_HALF_WIDTH - dirX * i * 59.0f;
        start.y = pos->y - 0.1f;
        end.x = start.x - dirX * span;
        end.z = start.z - dirZ * span;
        end.y = start.y;
        if (BgCheck_EntityLineTest3(&play->colCtx, &start, &end, &hit, &poly, true, false, false,
                                    true, &bgId, &this->dyna.actor, 0.0f)) {
            back = (start.x - hit.x) * dirX + (start.z - hit.z) * dirZ;
            if ((back >= 0.0f) && (back < nearest)) {
                nearest = back;
            }
        }
    }
    return (nearest < span) ? nearest : 0.0f;
}

static void BgIceGeneric_PlanSlide(BgIceGeneric* this, PlayState* play, s32 landing, s32 brake) {
    Actor* thisx = &this->dyna.actor;
    BgIceGenericSupport support;
    Vec3f pos;
    s32 hitObstacle;
    f32 dirX = 0.0f;
    f32 dirZ = 0.0f;
    f32 stopDistance;
    f32 distance;

    BgIceGeneric_GetSlideDirection(this, &dirX, &dirZ);
    stopDistance = BgIceGeneric_GetHorizontalStopDistance(this, play, dirX, dirZ, &hitObstacle);
    this->stopReason = hitObstacle ? ICE_BLOCK_STOP_COLLISION : ICE_BLOCK_STOP_NONE;
    this->targetPos.x = thisx->world.pos.x + (dirX * stopDistance);
    this->targetPos.y = thisx->world.pos.y;
    this->targetPos.z = thisx->world.pos.z + (dirZ * stopDistance);

    distance = this->slideOrigin - BgIceGeneric_AxisPosition(&thisx->world.pos, dirX, dirZ);
    while (distance < -0.01f) {
        distance += ICE_BLOCK_GRID_SIZE;
    }
    if (distance <= 0.01f) {
        if (landing && brake && (!hitObstacle || (stopDistance > 0.01f))) {
            this->targetPos = thisx->world.pos;
            this->stopReason = ICE_BLOCK_STOP_ROUGH;
            return;
        }
        distance = ICE_BLOCK_GRID_SIZE;
    }

    for (; distance <= stopDistance + 0.01f; distance += ICE_BLOCK_GRID_SIZE) {
        pos.x = thisx->world.pos.x + dirX * distance;
        pos.y = thisx->world.pos.y;
        pos.z = thisx->world.pos.z + dirZ * distance;
        if (hitObstacle && (distance >= stopDistance - 0.01f)) {
            pos = this->targetPos;
        }

        BgIceGeneric_QuerySupport(this, play, &pos, &support);
        // Raised switches still need the friction check on the tile below.
        if (!support.grounded && (!support.hasFloor || (support.floorY < pos.y))) {
            if (BgIceGeneric_HasCornerSupport(this, play, &pos)) {
                if (brake && (!hitObstacle || (distance < stopDistance - 0.01f))) {
                    this->targetPos = pos;
                    this->stopReason = ICE_BLOCK_STOP_ROUGH;
                    break;
                }
                continue;
            }
            if (landing) {
                f32 span = (distance < ICE_BLOCK_GRID_SIZE) ? distance : ICE_BLOCK_GRID_SIZE;
                f32 back = BgIceGeneric_RefineDrop(this, play, &pos, dirX, dirZ, span);

                pos.x -= dirX * back;
                pos.z -= dirZ * back;
                distance -= back;
            }
            // Fall rechecks the floor and handles a missing floor via reset.
            this->targetPos = pos;
            this->stopReason = (hitObstacle && (distance >= stopDistance - 0.01f)) ?
                                   ICE_BLOCK_STOP_BLOCKED_DROP : ICE_BLOCK_STOP_DROP;
            break;
        }

        // Preserve the exact wall position and impact sound on a rough final tile.
        if (hitObstacle && (distance >= stopDistance - 0.01f)) {
            break;
        }
        pos.y += 20.0f;
        if (brake || BgIceGeneric_IsRough(play, &pos, support.poly, support.bgId, thisx->world.pos.y)) {
            this->targetPos.x = pos.x;
            this->targetPos.z = pos.z;
            this->stopReason = ICE_BLOCK_STOP_ROUGH;
            break;
        }
    }
}

void BgIceGeneric_SetNextTarget(BgIceGeneric* this, PlayState* play) {
    f32 dirX;
    f32 dirZ;

    BgIceGeneric_GetSlideDirection(this, &dirX, &dirZ);
    this->slideOrigin = BgIceGeneric_AxisPosition(&this->dyna.actor.world.pos, dirX, dirZ);
    BgIceGeneric_PlanSlide(this, play, false, false);
}

// Shared downward acceleration. Callers choose the stopping height.
static s32 BgIceGeneric_StepDown(BgIceGeneric* this, f32 stopY) {
    Actor* thisx = &this->dyna.actor;

    thisx->velocity.y += ICE_BLOCK_FALL_ACCELERATION;
    return Math_StepToF(&thisx->world.pos.y, stopY, thisx->velocity.y);
}

static void BgIceGeneric_ResetRelocate(BgIceGeneric* this) {
    Actor* thisx = &this->dyna.actor;
    Vec3f orbDestination;

    if (this->resetOrbActive) {
        // Capture the orb's departure position before relocating the block.
        this->resetOrbStart.x = thisx->world.pos.x;
        this->resetOrbStart.y = this->targetPos.y + ICE_BLOCK_ORB_OFFSET(this);
        this->resetOrbStart.z = thisx->world.pos.z;

        orbDestination = thisx->home.pos;
        orbDestination.y += ICE_BLOCK_ORB_OFFSET(this);

        this->resetOrbTravelDistance = Math_Vec3f_DistXYZ(&this->resetOrbStart, &orbDestination);
        this->resetOrbTravelRatio = 1.0f;
    }

    thisx->speed = 0.0f;
    thisx->velocity.y = 0.0f;
    thisx->params = 0;
    this->blockBelow = NULL;

    Math_Vec3f_Copy(&thisx->world.pos, &thisx->home.pos);
    thisx->world.pos.y -= this->height;
    this->actionFunc = BgIceGeneric_ResetRise;
}

static void BgIceGeneric_StartResetSink(BgIceGeneric* this) {
    Actor* thisx = &this->dyna.actor;

    if ((sRewindMode != ICE_REWIND_EMPTY) && (thisx->room == sRewindRoom)) {
        BgIceGeneric_ClearRewind();
    }
    this->stopReason = ICE_BLOCK_STOP_NONE;
    this->blockBelow = NULL;
    // Keep horizontal momentum and any existing downward velocity.
    this->targetPos.y = thisx->world.pos.y;
    if (this->actionFunc != BgIceGeneric_Fall) {
        thisx->velocity.y = 0.0f;
    }
    thisx->params = 0;
    this->resetSinkTimer = HOB_RESET_SINK_FRAMES;
    this->actionFunc = BgIceGeneric_ResetSink;
}

static s32 BgIceGeneric_HasFollowers(BgIceGeneric* this, PlayState* play) {
    Actor* actor = play->actorCtx.actorLists[ACTORCAT_PROP].head;
    BgIceGeneric* candidate;

    while (actor != NULL) {
        if ((actor->id == ACTOR_BG_ICE_GENERIC) && (actor->update != NULL)) {
            candidate = (BgIceGeneric*)actor;
            if ((candidate->actionFunc == BgIceGeneric_Follow) && (candidate->blockBelow == this)) {
                return true;
            }
        }
        actor = actor->next;
    }

    return false;
}

static void BgIceGeneric_SpawnResetCylinder(BgIceGeneric* this, PlayState* play) {
    Actor* thisx = &this->dyna.actor;
    MagicWind* wind;

    wind = (MagicWind*)Actor_Spawn(&play->actorCtx, play, ACTOR_MAGIC_WIND, thisx->world.pos.x,
                                  thisx->world.pos.y, thisx->world.pos.z, 0, 0, 0, MAGIC_WIND_ROOM_RESET);

    if (wind != NULL) {
        wind->resetHome = thisx->home.pos;
        wind->resetSpeed = thisx->speed;
        wind->resetYaw = this->dyna.unk_158;
        wind->resetStartFrame = play->gameplayFrames;
    }
}

static s32 BgIceGeneric_CanReset(BgIceGeneric* this, PlayState* play) {
    Actor* thisx = &this->dyna.actor;

    if ((sRewindMode == ICE_REWIND_PLAY) && (thisx->room == sRewindRoom)) {
        return false;
    }

    if ((this->actionFunc != BgIceGeneric_Idle) &&
        (this->actionFunc != BgIceGeneric_Slide) &&
        (this->actionFunc != BgIceGeneric_Fall)) {
        return false;
    }

    if ((this->actionFunc != BgIceGeneric_Fall) && (thisx->velocity.y != 0.0f)) {
        return false;
    }

    if ((this->actionFunc == BgIceGeneric_Slide) || (this->actionFunc == BgIceGeneric_Fall)) {
        // Moving stacks need a coordinated reset, not an individual sink.
        if (BgIceGeneric_HasFollowers(this, play)) {
            return false;
        }
    } else if ((Actor_WorldDistXZToPoint(thisx, &thisx->home.pos) <= 1.0f) &&
               (thisx->world.pos.y >= thisx->home.pos.y - 1.0f) &&
               (thisx->world.pos.y <= thisx->home.pos.y + 1.0f)) {
        return false;
    }

    return true;
}

static s32 BgIceGeneric_RequestReset(BgIceGeneric* this, PlayState* play) {
    Actor* thisx = &this->dyna.actor;

    if (!BgIceGeneric_CanReset(this, play)) {
        return false;
    }

    BgIceGeneric_StartResetSink(this);
    this->resetOrbActive = (gHobResetAesthetics == HOB_RESET_ORB) ||
                           (gHobResetAesthetics == HOB_RESET_ORB_VORTEX) ||
                           (gHobResetAesthetics == HOB_RESET_ORB_COATING);
    if (this->resetOrbActive) {
        // The orb can remain visible above a block that is outside the culling volume.
        thisx->flags |= ACTOR_FLAG_DRAW_CULLING_DISABLED;
    }

    if ((gHobResetAesthetics == HOB_RESET_CYLINDER) || (gHobResetAesthetics == HOB_RESET_ORB_VORTEX)) {
        BgIceGeneric_SpawnResetCylinder(this, play);
    }

    if (((gHobResetAesthetics == HOB_RESET_COATING) || (gHobResetAesthetics == HOB_RESET_ORB_COATING)) &&
        (thisx->child == NULL)) {
        Actor_SpawnAsChild(&play->actorCtx, thisx, play, ACTOR_MAGIC_WIND, thisx->world.pos.x,
                           thisx->world.pos.y, thisx->world.pos.z, 0, 0, 0, MAGIC_WIND_COATING);
    }
    return true;
}

static void BgIceGeneric_ResetSink(BgIceGeneric* this, PlayState* play) {
    Actor* thisx = &this->dyna.actor;
    f32 stopY = this->targetPos.y - ICE_BLOCK_RESET_DEPTH;

    if (this->dyna.unk_150 != 0.0f) {
        GET_PLAYER(play)->stateFlags2 &= ~PLAYER_STATE2_4;
        this->dyna.unk_150 = 0.0f;
    }

    // Ignore landing surfaces while sinking, but respect horizontal obstacles.
    // A block that reaches the reset depth early waits for the shared duration.
    if (thisx->world.pos.y > stopY) {
        BgIceGeneric_StepHorizontal(this, play);

        if (BgIceGeneric_StepDown(this, stopY)) {
            thisx->speed = 0.0f;
            thisx->velocity.y = 0.0f;
        }
    }

    if (this->resetSinkTimer > 0) {
        this->resetSinkTimer--;
    }

    if (this->resetSinkTimer == 0) {
        BgIceGeneric_ResetRelocate(this);
    }
}

static BgIceGeneric* BgIceGeneric_FindBlockBelow(BgIceGeneric* this, PlayState* play) {
    Actor* thisx = &this->dyna.actor;
    Vec3f rayPos;
    CollisionPoly* floorPoly;
    DynaPolyActor* floorActor;
    s32 bgId = BGCHECK_SCENE;
    f32 floorY;
    f32 heightDifference;
    f32 supportHeight;

    rayPos = thisx->world.pos;
    rayPos.y += 20.0f;

    floorY = BgCheck_EntityRaycastDown6(
        &play->colCtx,
        &floorPoly,
        &bgId,
        thisx,
        &rayPos,
        0.0f
    );

    // Verify floor contact.
    if ((bgId == BGCHECK_SCENE) ||
        (floorY <= BGCHECK_Y_MIN) ||
        (floorY < thisx->world.pos.y - ICE_BLOCK_STACK_TOLERANCE) ||
        (floorY > thisx->world.pos.y + ICE_BLOCK_STACK_TOLERANCE)) {

        return NULL;
    }

    floorActor = DynaPoly_GetActor(&play->colCtx, bgId);

    // Verify actor identity.
    if ((floorActor == NULL) ||
        (floorActor == &this->dyna) ||
        (floorActor->actor.id != ACTOR_BG_ICE_GENERIC) ||
        (floorActor->actor.update == NULL)) {

        return NULL;
    }

    // Verify stack alignment against the top of the supporting block.
    supportHeight = ((BgIceGeneric*)floorActor)->height;
    heightDifference =
        thisx->world.pos.y - floorActor->actor.world.pos.y;

    if ((heightDifference < supportHeight - ICE_BLOCK_STACK_TOLERANCE) ||
        (heightDifference > supportHeight + ICE_BLOCK_STACK_TOLERANCE) ||
        (Actor_WorldDistXZToPoint(
            thisx, &floorActor->actor.world.pos
        ) > ICE_BLOCK_STACK_TOLERANCE)) {

        return NULL;
    }

    return (BgIceGeneric*)floorActor;
}

static s32 BgIceGeneric_IsMoving(BgIceGeneric* this) {
    return (this->actionFunc == BgIceGeneric_Slide) ||
           (this->actionFunc == BgIceGeneric_Follow) ||
           (this->actionFunc == BgIceGeneric_WaitForSupportLoss) ||
           (this->actionFunc == BgIceGeneric_Fall);
}

static Actor* BgIceGeneric_GetSupportActor(
    BgIceGeneric* this, PlayState* play) {

    Actor* actor = play->actorCtx.actorLists[ACTORCAT_PROP].head;

    while (actor != NULL) {
        if ((actor == (Actor*)this->blockBelow) &&
            (actor->id == ACTOR_BG_ICE_GENERIC) &&
            (actor->update != NULL)) {

            return actor;
        }

        actor = actor->next;
    }

    return NULL;
}

static void BgIceGeneric_StartSeparatedFall(BgIceGeneric* this) {
    Actor* thisx = &this->dyna.actor;

    this->blockBelow = NULL;
    thisx->speed = 0.0f;
    thisx->velocity.y = 0.0f;
    thisx->params = 1;

    Math_Vec3f_Copy(&this->targetPos, &thisx->world.pos);

    this->actionFunc = BgIceGeneric_Fall;
}

static s32 BgIceGeneric_Overlaps(BgIceGeneric* upper, BgIceGeneric* lower) {
    f32 dx = upper->dyna.actor.world.pos.x - lower->dyna.actor.world.pos.x;
    f32 dz = upper->dyna.actor.world.pos.z - lower->dyna.actor.world.pos.z;

    return (dx > -ICE_BLOCK_GRID_SIZE) && (dx < ICE_BLOCK_GRID_SIZE) &&
           (dz > -ICE_BLOCK_GRID_SIZE) && (dz < ICE_BLOCK_GRID_SIZE);
}

// Run from the carrier's update, after it moves. Do not copy its XZ or
// momentum. Exact edge contact is frame zero, gravity starts next tick.
static void BgIceGeneric_WaitForSupportLoss(BgIceGeneric* this, PlayState* play) {
    Actor* base = BgIceGeneric_GetSupportActor(this, play);
    BgIceGeneric* lower = (BgIceGeneric*)base;
    Actor* actor = &this->dyna.actor;

    if ((base == NULL) || !BgIceGeneric_Overlaps(this, lower) ||
        (base->world.pos.y + lower->height < actor->world.pos.y - 0.01f) ||
        (lower->actionFunc == BgIceGeneric_Fall) || (lower->actionFunc == BgIceGeneric_ResetSink)) {
        BgIceGeneric_StartSeparatedFall(this);
        return;
    }

    if (!BgIceGeneric_IsMoving(lower)) {
        // Partial overlap can support a stationary block indefinitely.
        this->blockBelow = NULL;
        actor->params = 0;
        this->actionFunc = BgIceGeneric_Idle;
    }
}

void BgIceGeneric_Follow(BgIceGeneric* this, PlayState* play) {
    Actor* thisx = &this->dyna.actor;
    Actor* actor = BgIceGeneric_GetSupportActor(this, play);
    BgIceGeneric* blockBelow;

    s32 supportMoving;
    s32 supportHorizontal;

    f32 dirX;
    f32 dirZ;
    f32 remainingDistance;
    f32 requestedDistance;

    // Ignore independent push input.
    if (this->dyna.unk_150 != 0.0f) {
        GET_PLAYER(play)->stateFlags2 &= ~PLAYER_STATE2_4;
        this->dyna.unk_150 = 0.0f;
    }

    if (actor == NULL) {
        BgIceGeneric_StartSeparatedFall(this);
        return;
    }

    blockBelow = (BgIceGeneric*)actor;

    supportMoving = BgIceGeneric_IsMoving(blockBelow);

    supportHorizontal =
        (blockBelow->actionFunc == BgIceGeneric_Slide) ||
        ((blockBelow->actionFunc == BgIceGeneric_Fall) && (actor->speed > 0.0f)) ||
        ((blockBelow->actionFunc == BgIceGeneric_Follow) &&
         (actor->speed > 0.0f));

    this->dyna.unk_158 = blockBelow->dyna.unk_158;

    BgIceGeneric_GetSlideDirection(this, &dirX, &dirZ);

    // Distance remaining before our own collision.
    remainingDistance =
        ((this->targetPos.x - thisx->world.pos.x) * dirX) +
        ((this->targetPos.z - thisx->world.pos.z) * dirZ);

    // Distance requested by the supporting block.
    requestedDistance =
        ((actor->world.pos.x - thisx->world.pos.x) * dirX) +
        ((actor->world.pos.z - thisx->world.pos.z) * dirZ);

    // UPPER COLLISION:
    // We cannot follow the support beyond our own collision limit.
    if ((supportHorizontal || (thisx->speed > 0.0f)) &&
        ((requestedDistance > remainingDistance + 0.01f) ||
         (supportHorizontal &&
          (requestedDistance >= remainingDistance - 0.01f)))) {

        thisx->world.pos.x = this->targetPos.x;
        thisx->world.pos.z = this->targetPos.z;

        thisx->speed = 0.0f;
        thisx->velocity.y = 0.0f;
        this->targetPos = thisx->world.pos;
        this->actionFunc = BgIceGeneric_WaitForSupportLoss;
        BgIceGeneric_WaitForSupportLoss(this, play);
        return;
    }

    // Reject invalid support states.
    if (!supportMoving &&
        ((blockBelow->actionFunc != BgIceGeneric_Idle) ||
         (actor->velocity.y != 0.0f))) {

        BgIceGeneric_StartSeparatedFall(this);
        return;
    }

    // Synchronize horizontal position.
    thisx->world.pos.x = actor->world.pos.x;
    thisx->world.pos.z = actor->world.pos.z;

    // The support continues sliding.
    if (supportHorizontal) {
        thisx->world.pos.y =
            actor->world.pos.y + blockBelow->height;

        thisx->speed = actor->speed;

        return;
    }

    // A socket stops only the carrier's XZ. Start both falls on frame zero.
    // Keep blockBelow for update ordering, not for horizontal movement.
    if ((blockBelow->actionFunc == BgIceGeneric_Fall) && (thisx->speed > 0.0f) &&
        (remainingDistance - requestedDistance > 0.01f)) {
        this->slideOrigin = BgIceGeneric_AxisPosition(&thisx->world.pos, dirX, dirZ);
        this->targetPos = thisx->world.pos;
        thisx->velocity.y = actor->velocity.y;
        thisx->params = 1;
        this->actionFunc = BgIceGeneric_Fall;
        return;
    }

    // LOWER COLLISION ON SOLID GROUND:
    // Continue independently if we still have momentum
    // and horizontal space available.
    if ((thisx->speed > 0.0f) &&
        (remainingDistance - requestedDistance > 0.01f)) {

        BgIceGeneric_SetNextTarget(this, play);

        if (Actor_WorldDistXZToPoint(
                thisx, &this->targetPos) > 1.0f) {

            this->blockBelow = NULL;
            thisx->params = 1;
            this->actionFunc = BgIceGeneric_Slide;

            return;
        }
    }

    // No remaining horizontal movement.
    // Continue following vertically if the support falls.
    thisx->speed = 0.0f;

    thisx->world.pos.y =
        actor->world.pos.y + blockBelow->height;

    if (supportMoving) {
        return;
    }

    // Both blocks have stopped.
    this->blockBelow = NULL;
    thisx->params = 0;

    Math_Vec3f_Copy(&this->targetPos, &thisx->world.pos);

    this->actionFunc = BgIceGeneric_Idle;
}
static void BgIceGeneric_AttachFollowers(BgIceGeneric* this, PlayState* play) {
    Actor* actor = play->actorCtx.actorLists[ACTORCAT_PROP].head;
    BgIceGeneric* candidate;
    f32 dirX;
    f32 dirZ;
    f32 stopDistance;

    while (actor != NULL) {
        if ((actor != &this->dyna.actor) &&
            (actor->id == ACTOR_BG_ICE_GENERIC) &&
            (actor->update != NULL) &&
            (actor->room == this->dyna.actor.room) &&
            (actor->velocity.y == 0.0f)) {

            candidate = (BgIceGeneric*)actor;

            if ((candidate->actionFunc == BgIceGeneric_Idle) &&
                (BgIceGeneric_FindBlockBelow(candidate, play) == this)) {

                candidate->blockBelow = this;
                candidate->actionFunc = BgIceGeneric_Follow;

                // Inherit the slide direction.
                candidate->dyna.unk_158 = this->dyna.unk_158;

                // Calculate this follower's own collision limit.
                BgIceGeneric_GetSlideDirection(candidate, &dirX, &dirZ);

                stopDistance = BgIceGeneric_GetHorizontalStopDistance(
                    candidate, play, dirX, dirZ, NULL);

                candidate->targetPos.x =
                    actor->world.pos.x + dirX * stopDistance;

                candidate->targetPos.y = actor->world.pos.y;

                candidate->targetPos.z =
                    actor->world.pos.z + dirZ * stopDistance;

                BgIceGeneric_AttachFollowers(candidate, play);
            } else if ((candidate->actionFunc == BgIceGeneric_Idle) &&
                       (actor->world.pos.y == this->dyna.actor.world.pos.y + this->height) &&
                       BgIceGeneric_Overlaps(candidate, this)) {
                candidate->blockBelow = this;
                candidate->actionFunc = BgIceGeneric_WaitForSupportLoss;
            }
        }

        actor = actor->next;
    }
}

static void BgIceGeneric_SyncFollowers(
    BgIceGeneric* this, PlayState* play, f32 momentum) {

    Actor* actor = play->actorCtx.actorLists[ACTORCAT_PROP].head;
    BgIceGeneric* follower;

    while (actor != NULL) {
        if ((actor != &this->dyna.actor) &&
            (actor->id == ACTOR_BG_ICE_GENERIC) &&
            (actor->update != NULL)) {

            follower = (BgIceGeneric*)actor;

            if ((follower->actionFunc == BgIceGeneric_Fall) && (follower->blockBelow == this)) {
                follower->lastMotionFrame = play->gameplayFrames;
                BgIceGeneric_Fall(follower, play);
                BgIceGeneric_SyncFollowers(follower, play, actor->speed);
            } else if ((follower->actionFunc == BgIceGeneric_WaitForSupportLoss) &&
                (follower->blockBelow == this)) {
                follower->lastMotionFrame = play->gameplayFrames;
                BgIceGeneric_WaitForSupportLoss(follower, play);
                BgIceGeneric_SyncFollowers(follower, play, 0.0f);
            } else if ((follower->actionFunc == BgIceGeneric_Follow) &&
                (follower->blockBelow == this)) {

                // Preserve momentum for the separation decision.
                actor->speed = momentum;

                follower->lastMotionFrame = play->gameplayFrames;

                BgIceGeneric_Follow(follower, play);

                // Pass the original momentum further up the stack.
                BgIceGeneric_SyncFollowers(
                    follower, play, momentum);
            }
        }

        actor = actor->next;
    }
}

void BgIceGeneric_Idle(BgIceGeneric* this, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Actor* thisx = &this->dyna.actor;
    if (this->dyna.unk_150 != 0.0f) {
        player->stateFlags2 &= ~PLAYER_STATE2_4;
        if ((this->dyna.unk_150 > 0.0f) && !Player_InCsMode(play)) {
            BgIceGeneric_SetNextTarget(this, play);
            if (Actor_WorldDistXZToPoint(thisx, &this->targetPos) > 1.0f) {
                if (thisx->room == play->roomCtx.curRoom.num) {
                    BgIceGeneric_BeginRewindLog(play);
                }
                thisx->flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
                thisx->params = 1;
                this->actionFunc = BgIceGeneric_Slide;
                BgIceGeneric_AttachFollowers(this, play);
            }
        }
        this->dyna.unk_150 = 0.0f;
    }
    
}

static const s8 sGravityProbes[][2] = {
    { 0, 0 }, { -1, -1 }, { -1, 1 }, { 1, -1 }, { 1, 1 },
    { 0, -1 }, { 0, 1 }, { -1, 0 }, { 1, 0 },
};

// During a surgical reset the old collision mesh can mask the socket
// bottom for an entire step. Look through that mesh, not through the floor.
static void BgIceGeneric_QueryGravityFloor(BgIceGeneric* this, PlayState* play, Vec3f* pos,
                                           BgIceGenericSupport* support) {
    DynaPolyActor* floor;
    Vec3f ray;

    BgIceGeneric_QuerySupport(this, play, pos, support);
    if (!support->hasFloor || (support->bgId == BGCHECK_SCENE)) {
        return;
    }
    floor = DynaPoly_GetActor(&play->colCtx, support->bgId);
    if ((floor != NULL) && (floor->actor.id == ACTOR_BG_ICE_GENERIC) &&
        (((BgIceGeneric*)floor)->actionFunc == BgIceGeneric_ResetSink)) {
        ray = *pos;
        ray.y += 20.0f;
        support->poly = NULL;
        support->bgId = BGCHECK_SCENE;
        support->floorY = BgCheck_EntityRaycastDown6(&play->colCtx, &support->poly, &support->bgId,
                                                    &floor->actor, &ray, 0.0f);
        support->hasFloor = support->floorY > BGCHECK_Y_MIN;
        support->grounded = false;
    }
}

// Most idle blocks need only one center ray. Probe inside the perimeter
// when the center is unsupported. Edge contact alone cannot bridge a socket.
static s32 BgIceGeneric_HasIdleSupport(BgIceGeneric* this, PlayState* play, BgIceGeneric** carrier) {
    Vec3f pos = this->dyna.actor.world.pos;
    Vec3f probe;
    BgIceGenericSupport sample;
    DynaPolyActor* floor;
    BgIceGeneric* lower;
    f32 top;
    s32 i;

    *carrier = NULL;
    for (i = 0; i < (s32)(sizeof(sGravityProbes) / sizeof(sGravityProbes[0])); i++) {
        probe = pos;
        probe.x += sGravityProbes[i][0] * (ICE_BLOCK_HALF_WIDTH - 0.1f);
        probe.z += sGravityProbes[i][1] * (ICE_BLOCK_HALF_WIDTH - 0.1f);
        BgIceGeneric_QueryGravityFloor(this, play, &probe, &sample);
        if (!sample.hasFloor) {
            continue;
        }
        floor = (sample.bgId == BGCHECK_SCENE) ? NULL : DynaPoly_GetActor(&play->colCtx, sample.bgId);
        if ((floor != NULL) && (floor->actor.id == ACTOR_BG_ICE_GENERIC)) {
            lower = (BgIceGeneric*)floor;
            top = floor->actor.world.pos.y + lower->height;
            if ((floor->actor.update == NULL) || (lower->actionFunc == BgIceGeneric_ResetSink) ||
                !BgIceGeneric_Overlaps(this, lower) || (top < pos.y - 0.01f) || (top > pos.y + 0.01f)) {
                continue;
            }
            if (lower->actionFunc == BgIceGeneric_Fall) {
                if (lower->lastMotionFrame == play->gameplayFrames) {
                    *carrier = lower;
                }
                continue;
            }
            return true;
        }
        if ((sample.floorY >= pos.y - 0.01f) &&
            ((sample.floorY <= pos.y + ICE_BLOCK_GROUND_TOLERANCE) ||
             ((floor != NULL) && (floor->actor.id == ACTOR_OBJ_SWITCH)))) {
            return true;
        }
    }
    return false;
}

// Resolve the room before any block moves. Only repeat on a support change:
// a block visited before its base must join the same frame-zero fall.
static void BgIceGeneric_CheckIdleGravity(PlayState* play) {
    static u32 lastFrame = (u32)-1;
    Actor* actor;
    BgIceGeneric* block;
    BgIceGeneric* carrier;
    s32 changed;

    if ((lastFrame == play->gameplayFrames) || HobRoomReset_IsRequested(play) ||
        (sRewindMode == ICE_REWIND_PLAY)) {
        return;
    }
    lastFrame = play->gameplayFrames;

    do {
        changed = false;
        for (actor = play->actorCtx.actorLists[ACTORCAT_PROP].head; actor != NULL; actor = actor->next) {
            if ((actor->id != ACTOR_BG_ICE_GENERIC) || (actor->room != play->roomCtx.curRoom.num) ||
                (actor->update == NULL) || (actor->init != NULL)) {
                continue;
            }
            block = (BgIceGeneric*)actor;
            if ((block->actionFunc == BgIceGeneric_Idle) && !BgIceGeneric_HasIdleSupport(block, play, &carrier)) {
                BgIceGeneric_StartSeparatedFall(block);
                block->blockBelow = carrier;
                block->lastMotionFrame = play->gameplayFrames;
                changed = true;
            }
        }
    } while (changed);
}


// Sample the center first (material priority on ties), then the perimeter.
// A wall hit already clipped XZ, so a flush rim must stay outside the probes.
// Return true if a departing actor obscured the floor. A stale hit must
// neither stop gravity nor trigger the missing-floor reset.
static s32 BgIceGeneric_FindLanding(BgIceGeneric* this, PlayState* play, BgIceGenericSupport* best) {
    Vec3f pos = this->dyna.actor.world.pos;
    Vec3f probe;
    BgIceGenericSupport sample;
    DynaPolyActor* floorActor;
    BgIceGeneric* lower;
    s32 obscured = false;
    f32 inset = ICE_BLOCK_HALF_WIDTH - 0.1f;
    s32 i;

    best->hasFloor = false;
    best->floorY = BGCHECK_Y_MIN;
    best->bgId = BGCHECK_SCENE;
    best->poly = NULL;
    for (i = 0; i < (s32)(sizeof(sGravityProbes) / sizeof(sGravityProbes[0])); i++) {
        probe = pos;
        probe.x += sGravityProbes[i][0] * inset;
        probe.z += sGravityProbes[i][1] * inset;
        BgIceGeneric_QueryGravityFloor(this, play, &probe, &sample);
        if (sample.hasFloor && (sample.floorY <= pos.y + 0.01f) && (sample.floorY > best->floorY)) {
            if (sample.bgId != BGCHECK_SCENE) {
                floorActor = DynaPoly_GetActor(&play->colCtx, sample.bgId);
                if ((floorActor != NULL) && (floorActor->actor.id == ACTOR_BG_ICE_GENERIC)) {
                    lower = (BgIceGeneric*)floorActor;
                    if ((lower == this->blockBelow) || (lower->actionFunc == BgIceGeneric_ResetSink) ||
                        !BgIceGeneric_Overlaps(this, lower) ||
                        ((lower->actionFunc == BgIceGeneric_Fall) &&
                         (floorActor->actor.velocity.y >= this->dyna.actor.velocity.y))) {
                        obscured = true;
                        continue;
                    }
                }
            }
            *best = sample;
        }
    }
    // DynaPoly can still report the carrier's previous height on the landing
    // frame. Its live top becomes a floor only once it has actually stopped.
    lower = this->blockBelow;
    if (lower != NULL) {
        f32 top = lower->dyna.actor.world.pos.y + lower->height;

        if (!BgIceGeneric_Overlaps(this, lower) || (lower->actionFunc != BgIceGeneric_Fall)) {
            if ((lower->actionFunc == BgIceGeneric_Idle) && BgIceGeneric_Overlaps(this, lower) &&
                (top <= pos.y + 0.01f) && (top > best->floorY)) {
                best->hasFloor = true;
                best->floorY = top;
                best->bgId = lower->dyna.bgId;
                best->poly = NULL;
            }
            this->blockBelow = NULL;
        } else {
            obscured = true;
        }
    }
    return obscured;
}

static void BgIceGeneric_Land(BgIceGeneric* this, PlayState* play, BgIceGenericSupport* support) {
    Actor* thisx = &this->dyna.actor;
    Vec3f probe = thisx->world.pos;
    s32 rough;

    Actor_PlaySfx(thisx, NA_SE_EV_BLOCK_BOUND);
    if (thisx->speed > 0.0f) {
        probe.y += 20.0f;
        rough = BgIceGeneric_IsRough(play, &probe, support->poly, support->bgId, thisx->world.pos.y);
        BgIceGeneric_PlanSlide(this, play, true, rough);
        if (Actor_WorldDistXZToPoint(thisx, &this->targetPos) > 0.01f) {
            this->actionFunc = BgIceGeneric_Slide;
            return;
        }
    }

    thisx->speed = 0.0f;
    thisx->params = 0;
    this->stopReason = ICE_BLOCK_STOP_NONE;
    this->targetPos = thisx->world.pos;
    this->actionFunc = BgIceGeneric_Idle;
}

void BgIceGeneric_Fall(BgIceGeneric* this, PlayState* play) {
    Actor* thisx = &this->dyna.actor;

    BgIceGenericSupport support;
    DynaPolyActor* floorActor;
    BgIceGeneric* floorBlock;

    s32 bgId = BGCHECK_SCENE;
    s32 floorMoving = false;
    s32 obscured;

    f32 floorY;

    // Advance XZ once at takeoff speed, including the frame that lands.
    if (thisx->speed > 0.0f) {
        BgIceGeneric_StepHorizontal(this, play);
        if (thisx->speed == 0.0f) {
            Actor_PlaySfx(thisx, NA_SE_EV_BLOCK_BOUND);
        }
    }
    obscured = BgIceGeneric_FindLanding(this, play, &support);
    floorY = support.floorY;
    bgId = support.bgId;

    // Keep flying across open gaps. targetPos.y holds takeoff height.
    if (!support.hasFloor && !obscured &&
        ((thisx->speed == 0.0f) || (thisx->world.pos.y <= this->targetPos.y - ICE_BLOCK_RESET_DEPTH))) {
        Math_Vec3f_Copy(&this->targetPos, &thisx->world.pos);
        thisx->speed = 0.0f;
        thisx->velocity.y = 0.0f;
        BgIceGeneric_StartResetSink(this);
        return;
    }

    // Check whether the detected floor is a moving ice block.
    if (bgId != BGCHECK_SCENE) {
        floorActor = DynaPoly_GetActor(&play->colCtx, bgId);

        if ((floorActor != NULL) &&
            (floorActor->actor.id == ACTOR_BG_ICE_GENERIC) &&
            (floorActor->actor.update != NULL)) {

            floorBlock = (BgIceGeneric*)floorActor;

            floorMoving =
                BgIceGeneric_IsMoving(floorBlock) ||
                (floorActor->actor.velocity.y != 0.0f);
        }
    }

    if (floorY > thisx->world.pos.y) {
        floorY = thisx->world.pos.y;
    }

    if (BgIceGeneric_StepDown(this, floorY)) {

        thisx->velocity.y = 0.0f;

        // Do not finish falling on a moving support.
        if (floorMoving) {
            return;
        }

        this->blockBelow = NULL;
        this->targetPos.y = floorY;
        BgIceGeneric_Land(this, play, &support);
    }
}

void BgIceGeneric_Slide(BgIceGeneric* this, PlayState* play) {
    s32 atTarget;
    Vec3f pos;
    Vec3f velocity;
    f32 spread;
    Actor* thisx = &this->dyna.actor;

    Math_StepToF(&thisx->speed, 10.0f, gHobBlockAcceleration);
    atTarget = Math_StepToF(&thisx->world.pos.x, this->targetPos.x, thisx->speed);
    atTarget &= Math_StepToF(&thisx->world.pos.z, this->targetPos.z, thisx->speed);
    if (atTarget) {
        if ((this->stopReason == ICE_BLOCK_STOP_DROP) || (this->stopReason == ICE_BLOCK_STOP_BLOCKED_DROP)) {
            // Frame zero ends at the edge. Gravity starts on the next update.
            if (this->stopReason == ICE_BLOCK_STOP_BLOCKED_DROP) {
                thisx->speed = 0.0f;
                Actor_PlaySfx(thisx, NA_SE_EV_BLOCK_BOUND);
            } else if (BgIceGeneric_HasSocketRim(this, play)) {
                thisx->speed = 0.0f;
            }
            thisx->velocity.y = 0.0f;
            this->actionFunc = BgIceGeneric_Fall;
            return;
        }

        thisx->speed = 0.0f;
        this->targetPos.x = thisx->world.pos.x;
        this->targetPos.z = thisx->world.pos.z;
        thisx->params = 0;
        if (this->stopReason == ICE_BLOCK_STOP_COLLISION) {
            Actor_PlaySfx(thisx, NA_SE_EV_BLOCK_BOUND);
        }
        this->stopReason = ICE_BLOCK_STOP_NONE;
        this->actionFunc = BgIceGeneric_Idle;
    } else if ((thisx->speed > 6.0f) ) {
        spread = Rand_CenteredFloat(120.0f);
        velocity.x = -(1.5f + Rand_ZeroOne()) * Math_SinS(this->dyna.unk_158);
        velocity.y = Rand_ZeroOne() + 1.0f;
        velocity.z = -(1.5f + Rand_ZeroOne()) * Math_CosS(this->dyna.unk_158);
        pos.x = thisx->world.pos.x - (60.0f * Math_SinS(this->dyna.unk_158)) - (Math_CosS(this->dyna.unk_158) * spread);
        pos.z = thisx->world.pos.z - (60.0f * Math_CosS(this->dyna.unk_158)) + (Math_SinS(this->dyna.unk_158) * spread);
        pos.y = thisx->world.pos.y;
        func_8002829C(play, &pos, &velocity, &sZeroVec, &sWhite, &sGray, 250, Rand_S16Offset(40, 15));
        spread = Rand_CenteredFloat(120.0f);
        pos.x = thisx->world.pos.x - (60.0f * Math_SinS(this->dyna.unk_158)) + (Math_CosS(this->dyna.unk_158) * spread);
        pos.z = thisx->world.pos.z - (60.0f * Math_CosS(this->dyna.unk_158)) - (Math_SinS(this->dyna.unk_158) * spread);
        func_8002829C(play, &pos, &velocity, &sZeroVec, &sWhite, &sGray, 250, Rand_S16Offset(40, 15));
        Actor_PlaySfx_Flagged(thisx, NA_SE_PL_SLIP_ICE_LEVEL - SFX_FLAG);
    }
}

// Evaluate the vanilla Farore transfer arc independently of the block's position.
static void BgIceGeneric_GetResetOrbTravelPos(BgIceGeneric* this, Vec3f* pos) {
    Actor* thisx = &this->dyna.actor;
    Vec3f destination = thisx->home.pos;
    f32 ratio = this->resetOrbTravelRatio;
    f32 arc;

    destination.y += ICE_BLOCK_ORB_OFFSET(this);

    pos->x = destination.x + (this->resetOrbStart.x - destination.x) * ratio;
    pos->y = destination.y + (this->resetOrbStart.y - destination.y) * ratio;
    pos->z = destination.z + (this->resetOrbStart.z - destination.z) * ratio;

    arc = this->resetOrbTravelDistance * sqrtf(ratio * (1.0f - ratio)) * ICE_BLOCK_ORB_ARC_FACTOR;
    pos->y += arc;
}

static void BgIceGeneric_UpdateResetOrbTransfer(BgIceGeneric* this, PlayState* play) {
    static Vec3f effectVel = { 0.0f, -0.05f, 0.0f };
    static Vec3f effectAccel = { 0.0f, -0.025f, 0.0f };
    static Color_RGBA8 effectPrimCol = { 255, 255, 255, 0 };
    static Color_RGBA8 effectEnvCol = { 100, 200, 0, 0 };
    Vec3f effectPos;
    f32 speed;
    f32 distance;

    if (!this->resetOrbActive || (this->resetOrbTravelRatio <= 0.0f)) {
        return;
    }

    distance = this->resetOrbTravelDistance;

    if (distance * this->resetOrbTravelRatio < ICE_BLOCK_ORB_TRAVEL_SPEED) {
        this->resetOrbTravelRatio = 0.0f;
    } else {
        speed = ICE_BLOCK_ORB_TRAVEL_SPEED / distance;

        if (speed < ICE_BLOCK_ORB_TRAVEL_MIN_STEP) {
            speed = ICE_BLOCK_ORB_TRAVEL_MIN_STEP;
        }

        Math_StepToF(&this->resetOrbTravelRatio, 0.0f, speed);
    }

    BgIceGeneric_GetResetOrbTravelPos(this, &effectPos);
    effectPos.x += Rand_CenteredFloat(6.0f);
    effectPos.y += 6.0f * Rand_ZeroOne();
    effectPos.z += Rand_CenteredFloat(6.0f);

    EffectSsKiraKira_SpawnDispersed(play, &effectPos, &effectVel, &effectAccel, &effectPrimCol, &effectEnvCol,
                                   1000, 16);
}

void BgIceGeneric_ResetRise(BgIceGeneric* this, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Actor* thisx = &this->dyna.actor;

    if (this->dyna.unk_150 != 0.0f) {
        player->stateFlags2 &= ~PLAYER_STATE2_4;
        this->dyna.unk_150 = 0.0f;
    }
    BgIceGeneric_UpdateResetOrbTransfer(this, play);

    if (Math_StepToF(&thisx->world.pos.y, thisx->home.pos.y, ICE_BLOCK_RESPAWN_SPEED(this))) {
        Math_Vec3f_Copy(&this->targetPos, &thisx->home.pos);
        this->actionFunc = BgIceGeneric_Idle;
        thisx->speed = 0.0f;
        if (this->resetOrbActive) {
            this->resetOrbActive = false;
            thisx->flags &= ~ACTOR_FLAG_DRAW_CULLING_DISABLED;
        }
        BgIceGeneric_RemoveCoating(thisx);
    }
}

void BgIceGeneric_Stuck(BgIceGeneric* this, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (this->dyna.unk_150 != 0.0f) {
        player->stateFlags2 &= ~PLAYER_STATE2_4;
        this->dyna.unk_150 = 0.0f;
    }
}

void BgIceGeneric_PressSwitchBelow(BgIceGeneric* this, PlayState* play) {
    Actor* thisx = &this->dyna.actor;
    Vec3f rayPos;
    CollisionPoly* floorPoly;
    DynaPolyActor* floorActor;
    s32 bgId;
    f32 floorY;

    rayPos = thisx->world.pos;
    rayPos.y += 20.0f;

        floorY = BgCheck_EntityRaycastDown6(
        &play->colCtx,
        &floorPoly,
        &bgId,
        thisx,
        &rayPos,
        0.0f
    );

     if ((bgId != BGCHECK_SCENE) &&
        (floorY >= thisx->world.pos.y - 20.0f)) {
        floorActor = DynaPoly_GetActor(&play->colCtx, bgId);

        if ((floorActor != NULL) &&
            (floorActor->actor.id == ACTOR_OBJ_SWITCH)) {
            DynaPolyActor_SetActorOnTop(floorActor);
            DynaPolyActor_SetSwitchPressed(floorActor);
        }
    }
}

void BgIceGeneric_Update(Actor* thisx, PlayState* play) {
    BgIceGeneric* this = (BgIceGeneric*)thisx;
    BgIceGenericActionFunc previousAction;
    f32 momentum = 0.0f;

    if (BgIceGeneric_UpdateRewind(this, play)) {
        return;
    }

    BgIceGeneric_CheckIdleGravity(play);

    // Trigger puzzle reset for eligible blocks in the current room.
    if (HobRoomReset_IsRequested(play) && (thisx->room == play->roomCtx.curRoom.num) &&
        (this->lastMotionFrame != play->gameplayFrames)) {

        if (BgIceGeneric_RequestReset(this, play)) {
            HobRoomReset_NotifyAccepted();
        }
    }

    // Capture the action that will actually run, after a reset request.
    previousAction = this->actionFunc;

    // Ignore push input while the block is moving.
    if (BgIceGeneric_IsMoving(this)) {
        if (this->dyna.unk_150 != 0.0f) {
            GET_PLAYER(play)->stateFlags2 &= ~PLAYER_STATE2_4;
            this->dyna.unk_150 = 0.0f;
        }
    }

    if (this->lastMotionFrame != play->gameplayFrames) {

        if ((previousAction == BgIceGeneric_Fall) && (this->blockBelow != NULL)) {
            // The carrier calls us after its own step, regardless of actor order.
            Actor* carrier = BgIceGeneric_GetSupportActor(this, play);

            if ((carrier != NULL) && (this->blockBelow->actionFunc == BgIceGeneric_Fall)) {
                return;
            }
            this->blockBelow = NULL;
        }

        if ((previousAction == BgIceGeneric_Follow) || (previousAction == BgIceGeneric_WaitForSupportLoss)) {

            // Followers are normally updated by the recursion.
            // Recover if the supporting actor disappears.
            if (BgIceGeneric_GetSupportActor(this, play) == NULL) {
                thisx->speed = 0.0f;

                previousAction(this, play);
                BgIceGeneric_SyncFollowers(this, play, 0.0f);
            }

        } else {

            // Capture horizontal momentum before Slide can clear it.
            if (previousAction == BgIceGeneric_Slide) {
                momentum = thisx->speed;
                Math_StepToF(&momentum, 10.0f, gHobBlockAcceleration);
            }

            this->actionFunc(this, play);

            if ((previousAction == BgIceGeneric_Slide) ||
                (previousAction == BgIceGeneric_Fall) || (previousAction == BgIceGeneric_ResetSink)) {

                BgIceGeneric_SyncFollowers(
                    this, play, momentum);
            }
        }
    }

    if ((thisx->velocity.y == 0.0f) &&
        (this->actionFunc != BgIceGeneric_ResetSink) &&
        (this->actionFunc != BgIceGeneric_ResetRise) &&
        (this->actionFunc != BgIceGeneric_Fall)) {

        BgIceGeneric_PressSwitchBelow(this, play);
    }
}

// Render the vanilla Farore pointer above the sink position and along its transfer arc.
static void BgIceGeneric_DrawResetOrb(BgIceGeneric* this, PlayState* play) {
    Actor* thisx = &this->dyna.actor;
    Vec3f orbPos;
    f32 ratio;
    f32 scale;
    f32 progress;
    f32 remaining;
    f32 flash;
    f32 timeProgress;
    s32 alpha = 255;

    if (!this->resetOrbActive) {
        return;
    }

    if (this->actionFunc == BgIceGeneric_ResetSink) {
        orbPos.x = thisx->world.pos.x;
        orbPos.y = this->targetPos.y + ICE_BLOCK_ORB_OFFSET(this);
        orbPos.z = thisx->world.pos.z;

        progress = (this->targetPos.y - thisx->world.pos.y) / ICE_BLOCK_RESET_DEPTH;
        timeProgress = 1.0f - ((f32)this->resetSinkTimer / HOB_RESET_SINK_FRAMES);
        ratio = progress;

        if (ratio < timeProgress) {
            ratio = timeProgress;
        }

        if (ratio > 1.0f) {
            ratio = 1.0f;
        }
    } else if (this->actionFunc == BgIceGeneric_ResetRise) {
        BgIceGeneric_GetResetOrbTravelPos(this, &orbPos);
        ratio = 1.0f;
        remaining = thisx->home.pos.y - thisx->world.pos.y;

        // Vanilla Warp Flash, without movement toward the camera.
        if (remaining < HOB_RESET_ORB_FLASH_FRAMES * ICE_BLOCK_RESPAWN_SPEED(this)) {
            flash = HOB_RESET_ORB_FLASH_FRAMES - (remaining / ICE_BLOCK_RESPAWN_SPEED(this));
            ratio = 1.0f + flash * 0.2f;
            alpha = 255 - (s32)(flash * 30.0f);
        }
    } else {
        return;
    }

    if ((ratio <= 0.0f) || (alpha <= 0)) {
        return;
    }

    scale = HOB_RESET_ORB_SCALE * ratio;

    HobReset_DrawOrb(play, &orbPos, scale, alpha);
}

void BgIceGeneric_Draw(Actor* thisx, PlayState* play) {
    BgIceGeneric* this = (BgIceGeneric*)thisx;

    // Hide a block that has reached the reset depth while waiting to relocate.
    if ((this->actionFunc != BgIceGeneric_ResetSink) ||
        (thisx->world.pos.y > this->targetPos.y - ICE_BLOCK_RESET_DEPTH)) {
        Gfx_DrawDListOpa(play, object_ice_objects_DL_000190);
    }
    BgIceGeneric_DrawResetOrb(this, play);
}
