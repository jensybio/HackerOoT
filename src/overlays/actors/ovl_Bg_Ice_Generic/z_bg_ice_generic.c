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

#include "assets/objects/object_ice_objects/object_ice_objects.h"

#define FLAGS ACTOR_FLAG_UPDATE_CULLING_DISABLED
#define ICE_BLOCK_HALF_WIDTH 60.0f
#define ICE_BLOCK_LOW_RAY_HEIGHT 5.0f
#define ICE_BLOCK_HIGH_RAY_HEIGHT 30.0f
#define ICE_BLOCK_RAY_OFFSET 50.0f
#define ICE_BLOCK_MAX_SLIDE_DISTANCE 3000.0f
#define ICE_BLOCK_GRID_SIZE 120.0f
#define ICE_BLOCK_FALL_THRESHOLD 20.0f
#define ICE_BLOCK_FALL_ACCELERATION 1.0f
#define ICE_BLOCK_HEIGHT 60.0f
#define ICE_BLOCK_STACK_TOLERANCE 1.0f

void BgIceGeneric_Init(Actor* thisx, PlayState* play);
void BgIceGeneric_Destroy(Actor* thisx, PlayState* play);
void BgIceGeneric_Update(Actor* thisx, PlayState* play);
void BgIceGeneric_Draw(Actor* thisx, PlayState* play);
void BgIceGeneric_Idle(BgIceGeneric* this, PlayState* play);
void BgIceGeneric_Slide(BgIceGeneric* this, PlayState* play);
void BgIceGeneric_Follow(BgIceGeneric* this, PlayState* play);
void BgIceGeneric_Fall(BgIceGeneric* this, PlayState* play);
void BgIceGeneric_Reset(BgIceGeneric* this, PlayState* play);
void BgIceGeneric_Stuck(BgIceGeneric* this, PlayState* play);
void BgIceGeneric_PressSwitchBelow(BgIceGeneric* this, PlayState* play);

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
    DynaPolyActor_Init(&this->dyna, 0);
    CollisionHeader_GetVirtual(&object_ice_objects_Col_0003F0, &colHeader);
    Math_Vec3f_Copy(&this->targetPos, &this->dyna.actor.home.pos);
    this->actionFunc = BgIceGeneric_Idle;

    this->blockBelow = NULL; // NEW

    this->dyna.bgId = DynaPoly_SetBgActor(play, &play->colCtx.dyna, &this->dyna.actor, colHeader);
    this->dyna.actor.params = 0;
}

void BgIceGeneric_Destroy(Actor* thisx, PlayState* play) {
    s32 pad;
    BgIceGeneric* this = (BgIceGeneric*)thisx;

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

static f32 BgIceGeneric_GetHorizontalStopDistance(BgIceGeneric* this, PlayState* play, f32 dirX, f32 dirZ) {
    Actor* thisx = &this->dyna.actor;
    Vec3f rayStart;
    Vec3f rayEnd;
    Vec3f hitPos;
    CollisionPoly* hitPoly;
    s32 bgId;
    f32 sideX;
    f32 sideZ;
    f32 nearestHitDistance = ICE_BLOCK_MAX_SLIDE_DISTANCE;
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
    };
    s32 i;
    s32 j;
    sideX = dirZ;
    sideZ = -dirX;

    for (j = 0; j < (s32)(sizeof(rayHeights) / sizeof(rayHeights[0])); j++) {
        for (i = 0; i < (s32)(sizeof(offsets) / sizeof(offsets[0])); i++) {
            rayStart.x = thisx->world.pos.x + (sideX * offsets[i]);
            rayStart.y = thisx->world.pos.y + rayHeights[j];
            rayStart.z = thisx->world.pos.z + (sideZ * offsets[i]);

            rayEnd.x = rayStart.x + (dirX * ICE_BLOCK_MAX_SLIDE_DISTANCE);
            rayEnd.y = rayStart.y;
            rayEnd.z = rayStart.z + (dirZ * ICE_BLOCK_MAX_SLIDE_DISTANCE);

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
                    (hitDistance < nearestHitDistance)) {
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

void BgIceGeneric_SetNextTarget(BgIceGeneric* this, PlayState* play) {
    Actor* thisx = &this->dyna.actor;
    s32 bgId;
    f32 dirX = 0.0f;
    f32 dirZ = 0.0f;
    f32 stopDistance;

    // Determine slide direction.
    switch (this->dyna.unk_158) {
        case 0:
            dirZ = 1.0f;
            break;

        case -0x8000:
            dirZ = -1.0f;
            break;

        case 0x4000:
            dirX = 1.0f;
            break;

        case -0x4000:
            dirX = -1.0f;
            break;
    }

    stopDistance = BgIceGeneric_GetHorizontalStopDistance(this, play, dirX, dirZ);

    this->targetPos.x = thisx->world.pos.x + (dirX * stopDistance);
    this->targetPos.y = thisx->world.pos.y;
    this->targetPos.z = thisx->world.pos.z + (dirZ * stopDistance);
 
    // Check for lower floors along the slide path.
    {
        Vec3f floorCheckPos;
        CollisionPoly* floorPoly;
        f32 floorY;
        f32 distance;

        for (distance = ICE_BLOCK_GRID_SIZE;
             distance <= stopDistance + 1.0f;
             distance += ICE_BLOCK_GRID_SIZE) {

            floorCheckPos.x = thisx->world.pos.x + dirX * distance;
            floorCheckPos.y = thisx->world.pos.y + 20.0f;
            floorCheckPos.z = thisx->world.pos.z + dirZ * distance;

            floorY = BgCheck_EntityRaycastDown6(
                &play->colCtx,
                &floorPoly,
                &bgId,
                thisx,
                &floorCheckPos,
                0.0f
            );

            if ((floorY > BGCHECK_Y_MIN) &&
                (floorY < thisx->world.pos.y - ICE_BLOCK_FALL_THRESHOLD)) {

                this->targetPos.x = floorCheckPos.x;
                this->targetPos.y = floorY;
                this->targetPos.z = floorCheckPos.z;
                break;
            }
        }
    }
}

/*
 * Checks if the block has fallen into any of the pits.
 */
void BgIceGeneric_CheckPits(BgIceGeneric* this, PlayState* play) {
    Actor* thisx = &this->dyna.actor;

    if (thisx->velocity.y > 0.0f) {
        thisx->velocity.y += 1.0f;

    if (Math_StepToF(&thisx->world.pos.y,
                    this->targetPos.y - 140.0f,
                    thisx->velocity.y)) {

            thisx->velocity.y = 0.0f;
            thisx->world.pos.x = thisx->home.pos.x;
            thisx->world.pos.y = thisx->home.pos.y - 60.0f;
            thisx->world.pos.z = thisx->home.pos.z;

            this->actionFunc = BgIceGeneric_Reset;
        }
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

    // Verify stack alignment.
    heightDifference =
        thisx->world.pos.y - floorActor->actor.world.pos.y;

    if ((heightDifference < ICE_BLOCK_HEIGHT - ICE_BLOCK_STACK_TOLERANCE) ||
        (heightDifference > ICE_BLOCK_HEIGHT + ICE_BLOCK_STACK_TOLERANCE) ||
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
           (this->actionFunc == BgIceGeneric_Fall);
}

void BgIceGeneric_Follow(BgIceGeneric* this, PlayState* play) {
    Actor* thisx = &this->dyna.actor;
    Player* player = GET_PLAYER(play);
    Actor* actor;
    BgIceGeneric* blockBelow;
    s32 supportMoving;

    // Ignore independent push input.
    if (this->dyna.unk_150 != 0.0f) {
        player->stateFlags2 &= ~PLAYER_STATE2_4;
        this->dyna.unk_150 = 0.0f;
    }

    // Verify that the supporting actor still exists.
    actor = play->actorCtx.actorLists[ACTORCAT_PROP].head;

    while ((actor != NULL) &&
           (actor != (Actor*)this->blockBelow)) {
        actor = actor->next;
    }

    if ((actor != NULL) &&
        (actor->id == ACTOR_BG_ICE_GENERIC) &&
        (actor->update != NULL)) {

        blockBelow = (BgIceGeneric*)actor;
        supportMoving = BgIceGeneric_IsMoving(blockBelow);

        if (supportMoving ||
            ((blockBelow->actionFunc == BgIceGeneric_Idle) &&
             (actor->velocity.y == 0.0f))) {

            // Synchronize position.
            thisx->world.pos.x = actor->world.pos.x;
            thisx->world.pos.z = actor->world.pos.z;
            thisx->world.pos.y =
                actor->world.pos.y + ICE_BLOCK_HEIGHT;

            Math_Vec3f_Copy(
                &this->targetPos, &thisx->world.pos
            );

            // Inherit direction and speed.
            this->dyna.unk_158 = blockBelow->dyna.unk_158;

            if (supportMoving) {
                thisx->speed = actor->speed;
                return;
            }
                        if ((blockBelow->actionFunc == BgIceGeneric_Idle) &&
                (thisx->speed > 0.0f)) {

                this->blockBelow = NULL;
                BgIceGeneric_SetNextTarget(this, play);

                if (Actor_WorldDistXZToPoint(thisx, &this->targetPos) > 1.0f) {
                    thisx->params = 1;
                    this->actionFunc = BgIceGeneric_Slide;
                    return;
                }
            }
        }
    }

    // Stop following.
    this->blockBelow = NULL;
    thisx->speed = 0.0f;
    Math_Vec3f_Copy(&this->targetPos, &thisx->world.pos);
    this->actionFunc = BgIceGeneric_Idle;
}

static void BgIceGeneric_AttachFollowers(BgIceGeneric* this, PlayState* play) {
    Actor* actor = play->actorCtx.actorLists[ACTORCAT_PROP].head;
    BgIceGeneric* candidate;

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

                BgIceGeneric_AttachFollowers(candidate, play);
            }
        }

        actor = actor->next;
    }
}

static void BgIceGeneric_SyncFollowers(BgIceGeneric* this, PlayState* play) {
    Actor* actor = play->actorCtx.actorLists[ACTORCAT_PROP].head;
    BgIceGeneric* follower;

    while (actor != NULL) {
        if ((actor != &this->dyna.actor) &&
            (actor->id == ACTOR_BG_ICE_GENERIC) &&
            (actor->update != NULL)) {

            follower = (BgIceGeneric*)actor;

            if ((follower->actionFunc == BgIceGeneric_Follow) &&
                (follower->blockBelow == this)) {

                BgIceGeneric_Follow(follower, play);

                BgIceGeneric_SyncFollowers(follower, play);
            }
        }

        actor = actor->next;
    }
}

void BgIceGeneric_Idle(BgIceGeneric* this, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Actor* thisx = &this->dyna.actor;
    if (thisx->velocity.y > 0.0f) {
        if (this->dyna.unk_150 != 0.0f) {
            player->stateFlags2 &= ~PLAYER_STATE2_4;
            this->dyna.unk_150 = 0.0f;
        }

        BgIceGeneric_CheckPits(this, play);
        return;
    }
    if (this->dyna.unk_150 != 0.0f) {
        player->stateFlags2 &= ~PLAYER_STATE2_4;
        if ((this->dyna.unk_150 > 0.0f) && !Player_InCsMode(play)) {
            BgIceGeneric_SetNextTarget(this, play);
            if (Actor_WorldDistXZToPoint(thisx, &this->targetPos) > 1.0f) {
                thisx->flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
                thisx->params = 1;
                this->actionFunc = BgIceGeneric_Slide;
                BgIceGeneric_AttachFollowers(this, play);
            }
        }
        this->dyna.unk_150 = 0.0f;
    }
    
}

void BgIceGeneric_Fall(BgIceGeneric* this, PlayState* play) {
    Actor* thisx = &this->dyna.actor;

    thisx->velocity.y += ICE_BLOCK_FALL_ACCELERATION;

    if (Math_StepToF(&thisx->world.pos.y,
                     this->targetPos.y,
                     thisx->velocity.y)) {

        thisx->velocity.y = 0.0f;
        thisx->speed = 0.0f;
        thisx->params = 0;

        Actor_PlaySfx(thisx, NA_SE_EV_BLOCK_BOUND);

        this->actionFunc = BgIceGeneric_Idle;
    }
}

void BgIceGeneric_Slide(BgIceGeneric* this, PlayState* play) {
    s32 atTarget;
    Vec3f pos;
    Vec3f velocity;
    f32 spread;
    Actor* thisx = &this->dyna.actor;

    Math_StepToF(&thisx->speed, 10.0f, 0.5f);
    atTarget = Math_StepToF(&thisx->world.pos.x, this->targetPos.x, thisx->speed);
    atTarget &= Math_StepToF(&thisx->world.pos.z, this->targetPos.z, thisx->speed);
    if (atTarget) {
        thisx->speed = 0.0f;

        // Start falling if the target floor is below us.
        if (this->targetPos.y <
            thisx->world.pos.y - ICE_BLOCK_FALL_THRESHOLD) {

            thisx->velocity.y = 0.0f;
            this->actionFunc = BgIceGeneric_Fall;
            return;
        }

        this->targetPos.x = thisx->world.pos.x;
        this->targetPos.z = thisx->world.pos.z;
        thisx->params = 0;
        Actor_PlaySfx(thisx, NA_SE_EV_BLOCK_BOUND);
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
    // BgIceGeneric_CheckPits(this, play);
}

void BgIceGeneric_Reset(BgIceGeneric* this, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Actor* thisx = &this->dyna.actor;

    if (this->dyna.unk_150 != 0.0f) {
        player->stateFlags2 &= ~PLAYER_STATE2_4;
        this->dyna.unk_150 = 0.0f;
    }
    if (Math_StepToF(&thisx->world.pos.y, thisx->home.pos.y, 1.0f)) {
        Math_Vec3f_Copy(&this->targetPos, &thisx->home.pos);
        this->actionFunc = BgIceGeneric_Idle;
        thisx->speed = 0.0f;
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

    BgIceGenericActionFunc previousAction = this->actionFunc;

    // Trigger puzzle reset if the block has moved from home.
    if ((play->state.input[0].press.button & BTN_DRIGHT) &&
        !(play->state.input[0].cur.button & BTN_L) &&
        (gHobDebugMode == HOB_DEBUG_NONE) &&
        (thisx->room == play->roomCtx.curRoom.num) &&
        (this->actionFunc == BgIceGeneric_Idle) &&
        (thisx->velocity.y == 0.0f) &&
        ((Actor_WorldDistXZToPoint(thisx, &thisx->home.pos) > 1.0f) ||
         (thisx->world.pos.y < thisx->home.pos.y - 1.0f) ||
         (thisx->world.pos.y > thisx->home.pos.y + 1.0f)) &&
        !Player_InCsMode(play)) {

        this->targetPos.y = thisx->world.pos.y;
        thisx->velocity.y = 1.0f;
    }

    // Ignore push input while the block is moving.
    if (BgIceGeneric_IsMoving(this)) {
        if (this->dyna.unk_150 != 0.0f) {
            GET_PLAYER(play)->stateFlags2 &= ~PLAYER_STATE2_4;
            this->dyna.unk_150 = 0.0f;
        }
    }

    this->actionFunc(this, play);

    if ((previousAction == BgIceGeneric_Slide) ||
    (previousAction == BgIceGeneric_Fall)) {

    BgIceGeneric_SyncFollowers(this, play);
}

    if ((thisx->velocity.y == 0.0f) &&
        (this->actionFunc != BgIceGeneric_Reset) &&
        (this->actionFunc != BgIceGeneric_Fall)) {

        BgIceGeneric_PressSwitchBelow(this, play);
    }
}

void BgIceGeneric_Draw(Actor* thisx, PlayState* play) {
    s32 pad;
    BgIceGeneric* this = (BgIceGeneric*)thisx;

    Gfx_DrawDListOpa(play, object_ice_objects_DL_000190);
}


