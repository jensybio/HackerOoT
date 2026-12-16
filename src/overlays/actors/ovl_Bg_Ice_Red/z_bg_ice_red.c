/*
 * File: z_bg_ice_red.c
 * Overlay: ovl_Bg_Ice_Red
 * Description: Climbable, resettable Zoraban red ice block
 */

#include "z_bg_ice_red.h"
#include "../ovl_En_Ice_Hono/z_en_ice_hono.h"
#include "controller.h"
#include "libc64/qrand.h"
#include "effect.h"
#include "gfx.h"
#include "gfx_setupdl.h"
#include "play_state.h"
#include "player.h"
#include "rand.h"
#include "sfx.h"
#include "sys_matrix.h"
#include "z_lib.h"
#include "assets/objects/object_ice_objects/object_ice_objects.h"
#include "hob_debug.h"
#include "hob_reset.h"
#include "overlays/actors/ovl_Magic_Wind/z_magic_wind.h"

#define FLAGS ACTOR_FLAG_UPDATE_CULLING_DISABLED
#define RED_ICE_SCALE 0.1f

void BgIceRed_Init(Actor* thisx, PlayState* play);
void BgIceRed_Destroy(Actor* thisx, PlayState* play);
void BgIceRed_Update(Actor* thisx, PlayState* play);
void BgIceRed_Draw(Actor* thisx, PlayState* play);

ActorProfile Bg_Ice_Red_Profile = {
    ACTOR_BG_ICE_RED,
    ACTORCAT_BG,
    FLAGS,
    OBJECT_ICE_OBJECTS,
    sizeof(BgIceRed),
    BgIceRed_Init,
    BgIceRed_Destroy,
    BgIceRed_Update,
    BgIceRed_Draw,
};

static ColliderCylinderInit sFlameColliderInit = {
    { COL_MATERIAL_NONE, AT_NONE, AC_ON | AC_TYPE_OTHER, OC1_NONE, OC2_TYPE_2, COLSHAPE_CYLINDER },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00000000, HIT_SPECIAL_EFFECT_NONE, 0x00 },
        { 0xFFCFFFFF, HIT_BACKLASH_NONE, 0x00 },
        ATELEM_NONE, ACELEM_ON, OCELEM_NONE,
    },
    { 60, 60, 0, { 0, 0, 0 } },
};

/* Flat face normals and explicit UVs keep the scrolling texture visible across each face. */
#define RED_VTX(x, y, z, nx, ny, nz, s, t) { { { x, y, z }, 0, { s, t }, { nx, ny, nz, 255 } } }
static Vtx sBlockVtx[] = {
    RED_VTX( 600, 600,  600, 0, 127, 0, 0, 2048), RED_VTX( 600, 600, -600, 0, 127, 0, 2048, 2048),
    RED_VTX(-600, 600, -600, 0, 127, 0, 2048, 0), RED_VTX(-600, 600,  600, 0, 127, 0, 0, 0),
    RED_VTX( 600,   0, -600, 127, 0, 0, 0, 1024), RED_VTX( 600, 600, -600, 127, 0, 0, 0, 0),
    RED_VTX( 600, 600,  600, 127, 0, 0, 2048, 0), RED_VTX( 600,   0,  600, 127, 0, 0, 2048, 1024),
    RED_VTX(-600,   0, -600, 0, 0, 129, 0, 1024), RED_VTX(-600, 600, -600, 0, 0, 129, 0, 0),
    RED_VTX( 600, 600, -600, 0, 0, 129, 2048, 0), RED_VTX( 600,   0, -600, 0, 0, 129, 2048, 1024),
    RED_VTX(-600,   0,  600, 129, 0, 0, 0, 1024), RED_VTX(-600, 600,  600, 129, 0, 0, 0, 0),
    RED_VTX(-600, 600, -600, 129, 0, 0, 2048, 0), RED_VTX(-600,   0, -600, 129, 0, 0, 2048, 1024),
    RED_VTX( 600,   0,  600, 0, 0, 127, 0, 1024), RED_VTX( 600, 600,  600, 0, 0, 127, 0, 0),
    RED_VTX(-600, 600,  600, 0, 0, 127, 2048, 0), RED_VTX(-600,   0,  600, 0, 0, 127, 2048, 1024),
    RED_VTX(-600,   0,  600, 0, 129, 0, 0, 2048), RED_VTX(-600,   0, -600, 0, 129, 0, 2048, 2048),
    RED_VTX( 600,   0, -600, 0, 129, 0, 2048, 0), RED_VTX( 600,   0,  600, 0, 129, 0, 0, 0),
};
#undef RED_VTX

static Color_RGBA8 sSteamPrim = { 250, 250, 250, 255 };
static Color_RGBA8 sSteamEnv = { 180, 180, 180, 255 };

void BgIceRed_Init(Actor* thisx, PlayState* play) {
    BgIceRed* this = (BgIceRed*)thisx;
    CollisionHeader* original = NULL;

    Actor_SetScale(thisx, RED_ICE_SCALE);
    thisx->colChkInfo.mass = MASS_IMMOVABLE;
    DynaPolyActor_Init(&this->dyna, 0);
    CollisionHeader_GetVirtual(&object_ice_objects_Col_0003F0, &original);

    /* Share mesh geometry, but use the original non-grabbable surface for both types. */
    this->collision = *original;
    this->surfaces[0] = original->surfaceTypeList[1];
    this->surfaces[1] = original->surfaceTypeList[1];
    this->collision.surfaceTypeList = this->surfaces;

    Collider_InitCylinder(play, &this->flameCollider);
    Collider_SetCylinder(play, &this->flameCollider, thisx, &sFlameColliderInit);
    Collider_UpdateCylinder(thisx, &this->flameCollider);

    this->dyna.bgId = DynaPoly_SetBgActor(play, &play->colCtx.dyna, thisx, &this->collision);
    if (this->dyna.bgId == BG_ACTOR_MAX) {
        Actor_Kill(thisx);
        return;
    }
    this->alpha = 255;
    this->state = RED_ICE_SOLID;
    this->resetPending = false;
    this->resetTimer = 0;
    this->resetOrbActive = false;
}

static void BgIceRed_RemoveCoating(Actor* thisx) {
    Actor* child = thisx->child;

    if ((child != NULL) && (child->id == ACTOR_MAGIC_WIND) && (child->params == MAGIC_WIND_COATING) &&
        (child->parent == thisx)) {
        thisx->child = NULL;
        child->parent = NULL;
        Actor_Kill(child);
    }
}

void BgIceRed_Destroy(Actor* thisx, PlayState* play) {
    BgIceRed* this = (BgIceRed*)thisx;

    BgIceRed_RemoveCoating(thisx);
    if (this->dyna.bgId != BG_ACTOR_MAX) {
        DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, this->dyna.bgId);
    }
    Collider_DestroyCylinder(play, &this->flameCollider);
}

static void BgIceRed_SpawnSteam(BgIceRed* this, PlayState* play) {
    Actor* actor = &this->dyna.actor;
    Vec3f pos = actor->world.pos;
    Vec3f velocity = { 0.0f, 1.0f, 0.0f };
    Vec3f accel = { 0.0f, 0.8f, 0.0f };
    s16 angle = (s16)(play->state.frames * 0x2000);

    pos.x += 55.0f * Math_SinS(angle);
    pos.z += 55.0f * Math_CosS(angle);
    pos.y += 10.0f;
    func_8002829C(play, &pos, &velocity, &accel, &sSteamPrim, &sSteamEnv, 450, 45);
}

static s32 BgIceRed_Overlaps(Actor* actor, Actor* other, f32 halfWidth, f32 height) {
    f32 dx = other->world.pos.x - actor->home.pos.x;
    f32 dy = other->world.pos.y - actor->home.pos.y;
    f32 dz = other->world.pos.z - actor->home.pos.z;
    f32 limit = 60.0f + halfWidth;

    return (dx > -limit) && (dx < limit) && (dz > -limit) && (dz < limit) &&
           (dy > -height) && (dy < 60.0f);
}

static s32 BgIceRed_CanRestore(BgIceRed* this, PlayState* play) {
    Actor* actor = &this->dyna.actor;
    Actor* other = play->actorCtx.actorLists[ACTORCAT_PROP].head;

    if (BgIceRed_Overlaps(actor, &GET_PLAYER(play)->actor, 20.0f, 70.0f)) {
        return false;
    }
    while (other != NULL) {
        if ((other->id == ACTOR_BG_ICE_GENERIC) && (other->room == actor->room) &&
            BgIceRed_Overlaps(actor, other, 60.0f, 60.0f)) {
            return false;
        }
        other = other->next;
    }
    return true;
}

static void BgIceRed_Restore(BgIceRed* this, PlayState* play) {
    Actor* actor = &this->dyna.actor;

    Math_Vec3f_Copy(&actor->world.pos, &actor->home.pos);
    actor->world.pos.y -= HOB_RESET_RISE_FRAMES * HOB_RESET_RISE_SPEED;

    Actor_SetScale(actor, RED_ICE_SCALE);
    this->alpha = 255;

    this->flameCollider.base.acFlags &= ~AC_HIT;
    this->flameCollider.base.ac = NULL;

    DynaPoly_EnableCollision(
        play, &play->colCtx.dyna, this->dyna.bgId
    );

    this->state = RED_ICE_RISING;
    this->resetPending = false;
}

void BgIceRed_Update(Actor* thisx, PlayState* play) {
    BgIceRed* this = (BgIceRed*)thisx;

    // Request a reset.
    if ((play->state.input[0].press.button & BTN_DRIGHT) &&
        !(play->state.input[0].cur.button & BTN_L) &&
        (gHobDebugMode == HOB_DEBUG_NONE) &&
        (thisx->room == play->roomCtx.curRoom.num) &&
        !Player_InCsMode(play) &&
        !this->resetPending &&
        ((this->state == RED_ICE_MELTING) ||
         (this->state == RED_ICE_MELTED))) {

        this->resetPending = true;
        this->resetTimer = HOB_RESET_SINK_FRAMES;
        this->resetOrbActive = (gHobResetAesthetics == HOB_RESET_ORB) ||
                               (gHobResetAesthetics == HOB_RESET_ORB_VORTEX) ||
                               (gHobResetAesthetics == HOB_RESET_ORB_COATING);

        if (this->resetOrbActive) {
            thisx->flags |= ACTOR_FLAG_DRAW_CULLING_DISABLED;
        }

        if (((gHobResetAesthetics == HOB_RESET_COATING) || (gHobResetAesthetics == HOB_RESET_ORB_COATING)) &&
            (thisx->child == NULL)) {
            Actor_SpawnAsChild(&play->actorCtx, thisx, play, ACTOR_MAGIC_WIND, thisx->world.pos.x,
                               thisx->world.pos.y, thisx->world.pos.z, 0, 0, 0, MAGIC_WIND_COATING);
        }

        HobRoomReset_NotifyAccepted();
    }

    // Match the blue block's sinking duration.
    if (this->resetPending && (this->resetTimer > 0)) {
        this->resetTimer--;
    }

    // Restore on the same update as movable ice, even if melting is unfinished.
    if (this->resetPending && (this->resetTimer == 0)) {
        BgIceRed_Restore(this, play);
        return;
    }

    switch (this->state) {
        case RED_ICE_SOLID:
            if (this->flameCollider.base.acFlags & AC_HIT) {
                this->flameCollider.base.acFlags &= ~AC_HIT;

                if ((this->flameCollider.base.ac != NULL) &&
                    (this->flameCollider.base.ac->id ==
                     ACTOR_EN_ICE_HONO)) {
                    // NEW    
                    EnIceHono* flame = (EnIceHono*)this->flameCollider.base.ac;
                    if (!flame->hasMeltedIce) {
                        flame->hasMeltedIce = true;
                        this->state = RED_ICE_MELTING;
                        Actor_PlaySfx(thisx, NA_SE_EV_ICE_MELT);
                        break;
                    }
                }
            }

            Collider_UpdateCylinder(thisx, &this->flameCollider);
            CollisionCheck_SetAC(
                play, &play->colChkCtx,
                &this->flameCollider.base
            );
            break;

        case RED_ICE_MELTING:
            this->alpha -= 5;
            thisx->scale.y = RED_ICE_SCALE * this->alpha / 255.0f;

            if (this->alpha > 0) {
                if (this->alpha > 180 ||
                    (this->alpha > 60 && Rand_ZeroOne() < 0.5f)) {

                    BgIceRed_SpawnSteam(this, play);
                }
            } else {
                this->alpha = 0;
                thisx->scale.y = 0.0001f;

                DynaPoly_DisableCollision(
                    play, &play->colCtx.dyna, this->dyna.bgId
                );

                this->state = RED_ICE_MELTED;
            }
            break;

        case RED_ICE_MELTED:
            break;

        case RED_ICE_RISING:
            if (Math_StepToF(&thisx->world.pos.y,
                             thisx->home.pos.y,
                             HOB_RESET_RISE_SPEED)) {

                this->state = RED_ICE_SOLID;
                if (this->resetOrbActive) {
                    this->resetOrbActive = false;
                    thisx->flags &= ~ACTOR_FLAG_DRAW_CULLING_DISABLED;
                }
                BgIceRed_RemoveCoating(thisx);
            }
            break;
    }
}

static void BgIceRed_DrawResetOrb(BgIceRed* this, PlayState* play) {
    Actor* thisx = &this->dyna.actor;
    Vec3f orbPos = thisx->home.pos;
    f32 ratio = 1.0f;
    f32 remaining;
    f32 flash;
    s32 alpha = 255;

    if (!this->resetOrbActive) {
        return;
    }

    // Destroyed ice is recreated in place; no transfer animation is needed.
    orbPos.y += HOB_RESET_ORB_Y_OFFSET;

    if (this->resetPending) {
        ratio = 1.0f - ((f32)this->resetTimer / HOB_RESET_SINK_FRAMES);
    } else if (this->state == RED_ICE_RISING) {
        remaining = thisx->home.pos.y - thisx->world.pos.y;

        if (remaining < HOB_RESET_ORB_FLASH_FRAMES * HOB_RESET_RISE_SPEED) {
            flash = HOB_RESET_ORB_FLASH_FRAMES - (remaining / HOB_RESET_RISE_SPEED);
            ratio = 1.0f + flash * 0.2f;
            alpha = 255 - (s32)(flash * 30.0f);
        }
    } else {
        return;
    }

    if ((ratio > 0.0f) && (alpha > 0)) {
        HobReset_DrawOrb(play, &orbPos, HOB_RESET_ORB_SCALE * ratio, alpha);
    }
}

void BgIceRed_Draw(Actor* thisx, PlayState* play) {
    BgIceRed* this = (BgIceRed*)thisx;
    s32 i;

    if (this->state == RED_ICE_MELTED) {
        BgIceRed_DrawResetOrb(this, play);
        return;
    }

    OPEN_DISPS(play->state.gfxCtx, __FILE__, __LINE__);
    Gfx_SetupDL_25Xlu(play->state.gfxCtx);
    MATRIX_FINALIZE_AND_LOAD(POLY_XLU_DISP++, play->state.gfxCtx, __FILE__, __LINE__);
    func_8002ED80(thisx, play, 0);
    gDPSetEnvColor(POLY_XLU_DISP++, 255, 0, 0, this->alpha);
    gSPSegment(POLY_XLU_DISP++, 0x08,
               Gfx_TwoTexScroll(play->state.gfxCtx, G_TX_RENDERTILE, -play->gameplayFrames & 0x7F,
                                -play->gameplayFrames & 0x7F, 0x20, 0x20, 1, -play->gameplayFrames & 0x7F,
                                play->gameplayFrames & 0x7F, 0x20, 0x20));
    gDPPipeSync(POLY_XLU_DISP++);
    gDPSetTextureLUT(POLY_XLU_DISP++, G_TT_NONE);
    gSPTexture(POLY_XLU_DISP++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPLoadTextureBlock(POLY_XLU_DISP++, gRedIceBlockTex, G_IM_FMT_I, G_IM_SIZ_8b, 32, 32, 0,
                        G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gDPTileSync(POLY_XLU_DISP++);
    gDPSetTile(POLY_XLU_DISP++, G_IM_FMT_I, G_IM_SIZ_8b, 4, 0, 1, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, 1,
               G_TX_NOMIRROR | G_TX_WRAP, 5, 1);
    gDPSetTileSize(POLY_XLU_DISP++, 1, 0, 0, 0x007C, 0x007C);
    gDPSetCombineLERP(POLY_XLU_DISP++, TEXEL1, PRIMITIVE, PRIM_LOD_FRAC, TEXEL0,
                      TEXEL1, TEXEL0, PRIM_LOD_FRAC, TEXEL0, PRIMITIVE, ENVIRONMENT, COMBINED,
                      ENVIRONMENT, COMBINED, 0, ENVIRONMENT, 0);
    gDPSetRenderMode(POLY_XLU_DISP++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_XLU_SURF2);
    gSPClearGeometryMode(POLY_XLU_DISP++, G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR);
    gSPSetGeometryMode(POLY_XLU_DISP++, G_CULL_BACK | G_FOG | G_LIGHTING);
    gDPSetPrimColor(POLY_XLU_DISP++, 0x80, 0x80, 255, 255, 170, 255);
    gSPDisplayList(POLY_XLU_DISP++, 0x08000000);
    gSPVertex(POLY_XLU_DISP++, sBlockVtx, 24, 0);
    for (i = 0; i < 24; i += 4) {
        gSP2Triangles(POLY_XLU_DISP++, i, i + 1, i + 2, 0, i, i + 2, i + 3, 0);
    }
    CLOSE_DISPS(play->state.gfxCtx, __FILE__, __LINE__);

    BgIceRed_DrawResetOrb(this, play);
}
