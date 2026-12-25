/*
 * File: z_magic_wind.c
 * Overlay: ovl_Magic_Wind
 * Description: Farore's Wind
 */

#include "z_magic_wind.h"

#include "array_count.h"
#include "gfx.h"
#include "gfx_setupdl.h"
#include "printf.h"
#include "sfx.h"
#include "translation.h"
#include "curve.h"
#include "play_state.h"
#include "player.h"
#include "hob_reset.h"
#include "z_lib.h"
#include "sys_matrix.h"
#include "segmented_address.h"
#include "overlays/actors/ovl_Bg_Ice_Generic/z_bg_ice_generic.h"
#include "overlays/actors/ovl_Bg_Ice_Red/z_bg_ice_red.h"

#define FLAGS (ACTOR_FLAG_UPDATE_CULLING_DISABLED | ACTOR_FLAG_UPDATE_DURING_OCARINA)

void MagicWind_Init(Actor* thisx, PlayState* play);
void MagicWind_Destroy(Actor* thisx, PlayState* play);
void MagicWind_Update(Actor* thisx, PlayState* play);
void MagicWind_Draw(Actor* thisx, PlayState* play);

void MagicWind_Shrink(MagicWind* this, PlayState* play);
void MagicWind_WaitForTimer(MagicWind* this, PlayState* play);
void MagicWind_FadeOut(MagicWind* this, PlayState* play);
void MagicWind_WaitAtFullSize(MagicWind* this, PlayState* play);
void MagicWind_Grow(MagicWind* this, PlayState* play);

ActorProfile Magic_Wind_Profile = {
    /**/ ACTOR_MAGIC_WIND,
    /**/ ACTORCAT_ITEMACTION,
    /**/ FLAGS,
    /**/ OBJECT_GAMEPLAY_KEEP,
    /**/ sizeof(MagicWind),
    /**/ MagicWind_Init,
    /**/ MagicWind_Destroy,
    /**/ MagicWind_Update,
    /**/ MagicWind_Draw,
};

#include "assets/overlays/ovl_Magic_Wind/ovl_Magic_Wind.c"

// World-space shell: two units outside every face of a 120 x 120 x 60 block.
#define COAT_VTX(x, y, z, s, t) { { { x, y, z }, 0, { s, t }, { 255, 255, 255, 255 } } }
static Vtx sCoatingVtx[] = {
    // Top
    COAT_VTX( 62, 62,  62,    0, 2048), COAT_VTX( 62, 62, -62, 2048, 2048),
    COAT_VTX(-62, 62, -62, 2048,    0), COAT_VTX(-62, 62,  62,    0,    0),
    // Right
    COAT_VTX( 62, -2, -62,    0, 1024), COAT_VTX( 62, 62, -62,    0,    0),
    COAT_VTX( 62, 62,  62, 2048,    0), COAT_VTX( 62, -2,  62, 2048, 1024),
    // Back
    COAT_VTX(-62, -2, -62,    0, 1024), COAT_VTX(-62, 62, -62,    0,    0),
    COAT_VTX( 62, 62, -62, 2048,    0), COAT_VTX( 62, -2, -62, 2048, 1024),
    // Left
    COAT_VTX(-62, -2,  62,    0, 1024), COAT_VTX(-62, 62,  62,    0,    0),
    COAT_VTX(-62, 62, -62, 2048,    0), COAT_VTX(-62, -2, -62, 2048, 1024),
    // Front
    COAT_VTX( 62, -2,  62,    0, 1024), COAT_VTX( 62, 62,  62,    0,    0),
    COAT_VTX(-62, 62,  62, 2048,    0), COAT_VTX(-62, -2,  62, 2048, 1024),
    // Bottom
    COAT_VTX(-62, -2,  62,    0, 2048), COAT_VTX(-62, -2, -62,    0,    0),
    COAT_VTX( 62, -2, -62, 2048,    0), COAT_VTX( 62, -2,  62, 2048, 2048),
};
#undef COAT_VTX

static u8 sAlphaUpdVals[] = {
    0x00, 0x03, 0x04, 0x07, 0x09, 0x0A, 0x0D, 0x0F, 0x11, 0x12, 0x15, 0x16, 0x19, 0x1B, 0x1C, 0x1F, 0x21, 0x23,
};

void MagicWind_SetupAction(MagicWind* this, MagicWindFunc actionFunc) {
    this->actionFunc = actionFunc;
}

// The paired cylinders share an animation but have independent world positions.
// Count from the start of kaze1. The fade overlaps growth and ends with uninterrupted kaze3.
#define HOB_LINK_WIND_DELAY_FRAMES 30
#define HOB_LINK_WIND_VISIBLE_FRAMES 42
#define HOB_LINK_WIND_FADE_FRAMES 30

static void MagicWind_LinkReset(MagicWind* this, PlayState* play) {
    u32 elapsed = play->gameplayFrames - this->resetStartFrame;
    u32 remaining;

    if (elapsed < HOB_LINK_WIND_DELAY_FRAMES) {
        return;
    }
    if (elapsed >= HOB_LINK_WIND_DELAY_FRAMES + HOB_LINK_WIND_VISIBLE_FRAMES) {
        this->windVolume = 0.0f;
        Actor_Kill(&this->actor);
        return;
    }

    remaining = HOB_LINK_WIND_DELAY_FRAMES + HOB_LINK_WIND_VISIBLE_FRAMES - elapsed;
    SkelCurve_Update(play, &this->skelCurve);

    // One envelope drives the vertex alpha and this instance's sound.
    if (this->windVolume == 0.0f) {
        this->windVolume = 1.0f;
        Audio_PlaySfxGeneral(NA_SE_PL_MAGIC_WIND_NORMAL, &this->actor.projectedPos, 4, &gSfxDefaultFreqAndVolScale,
                             &this->windVolume, &gSfxDefaultReverb);
    }
    if (remaining < HOB_LINK_WIND_FADE_FRAMES) {
        this->windVolume = (f32)remaining / HOB_LINK_WIND_FADE_FRAMES;
    }
}

static void MagicWind_RoomReset(MagicWind* this, PlayState* play) {
    Actor* thisx = &this->actor;
    u32 elapsed = play->gameplayFrames - this->resetStartFrame + 1;

    if (elapsed >= HOB_RESET_TOTAL_FRAMES) {
        Actor_Kill(thisx);
        return;
    }

    while (this->resetAge < elapsed) {
        if (this->resetAge >= HOB_RESET_SINK_FRAMES) {
            Math_StepToF(&this->resetSpeed, 0.0f, HOB_RESET_CYLINDER_DECELERATION);
        }

        // Pure VFX: preserve the initial motion without collision checks.
        thisx->world.pos.x += Math_SinS(this->resetYaw) * this->resetSpeed;
        thisx->world.pos.z += Math_CosS(this->resetYaw) * this->resetSpeed;
        this->resetAge++;
    }

    if (this->resetAge < HOB_RESET_CYLINDER_GROW_FRAMES) {
        this->skelCurve.curFrame = 60.0f * this->resetAge / HOB_RESET_CYLINDER_GROW_FRAMES;
    } else {
        this->skelCurve.curFrame = 60.0f;
    }

    SkelCurve_Update(play, &this->skelCurve);
}

// Detach both references before either actor can be freed.
static void MagicWind_DetachCoating(Actor* thisx) {
    if ((thisx->parent != NULL) && (thisx->parent->child == thisx)) {
        thisx->parent->child = NULL;
    }
    thisx->parent = NULL;
}

static void MagicWind_Coating(MagicWind* this, PlayState* play) {
    Actor* thisx = &this->actor;
    Actor* parent = thisx->parent;
    u32 elapsed = play->gameplayFrames - this->resetStartFrame + 1;

    if ((parent == NULL) || (parent->update == NULL) || (elapsed >= HOB_RESET_TOTAL_FRAMES)) {
        MagicWind_DetachCoating(thisx);
        Actor_Kill(thisx);
        return;
    }

    this->resetAge = elapsed;
    Math_Vec3f_Copy(&thisx->world.pos, &parent->world.pos);
}

void MagicWind_Init(Actor* thisx, PlayState* play) {
    MagicWind* this = (MagicWind*)thisx;
    Player* player = GET_PLAYER(play);

    if (thisx->params == MAGIC_WIND_COATING) {
        this->resetAge = 0;
        this->resetStartFrame = play->gameplayFrames;
        thisx->flags |= ACTOR_FLAG_DRAW_CULLING_DISABLED;
        SkelCurve_Clear(&this->skelCurve);
        MagicWind_SetupAction(this, MagicWind_Coating);
        return;
    }

    if (!SkelCurve_Init(play, &this->skelCurve, &sSkel, &sAnim)) {
        PRINTF(T("Magic_Wind_Actor_ct():コンストラクト失敗\n", "Magic_Wind_Actor_ct(): Construct failed\n"));
    }
    if (thisx->params == MAGIC_WIND_LINK_RESET) {
        this->resetStartFrame = play->gameplayFrames;
        this->windVolume = 0.0f;
        thisx->flags |= ACTOR_FLAG_DRAW_CULLING_DISABLED;
        SkelCurve_SetAnim(&this->skelCurve, &sAnim, 0.0f, 60.0f, 0.0f, 1.0f);
        MagicWind_SetupAction(this, MagicWind_LinkReset);
        return;
    }

    if (thisx->params == MAGIC_WIND_ROOM_RESET) {
        this->resetAge = 0;
        this->resetHome = thisx->world.pos;
        this->resetSpeed = 0.0f;
        this->resetYaw = 0;
        this->resetStartFrame = play->gameplayFrames;
        thisx->flags |= ACTOR_FLAG_DRAW_CULLING_DISABLED;

        // Sample the original animation directly, rather than advancing it at vanilla speed.
        SkelCurve_SetAnim(&this->skelCurve, &sAnim, 0.0f, 60.0f, 0.0f, 0.0f);
        SkelCurve_Update(play, &this->skelCurve);
        MagicWind_SetupAction(this, MagicWind_RoomReset);
        return;
    }

    this->actor.room = -1;
    switch (this->actor.params) {
        case 0:
            SkelCurve_SetAnim(&this->skelCurve, &sAnim, 0.0f, 60.0f, 0.0f, 1.0f);
            this->timer = 29;
            MagicWind_SetupAction(this, MagicWind_WaitForTimer);
            break;
        case 1:
            SkelCurve_SetAnim(&this->skelCurve, &sAnim, 60.0f, 0.0f, 60.0f, -1.0f);
            MagicWind_SetupAction(this, MagicWind_Shrink);
            LOG_STRING_T("表示開始", "Start displaying", "../z_magic_wind.c", 486);
            Player_PlaySfx(player, NA_SE_PL_MAGIC_WIND_WARP);
            break;
    }
}

void MagicWind_Destroy(Actor* thisx, PlayState* play) {
    MagicWind* this = (MagicWind*)thisx;
    if (thisx->params == MAGIC_WIND_COATING) {
        MagicWind_DetachCoating(thisx);
        return;
    }

    if (thisx->params == MAGIC_WIND_LINK_RESET) {
        // Remove both active and queued references before the volume pointer expires.
        Audio_StopSfxByPosAndId(&thisx->projectedPos, NA_SE_PL_MAGIC_WIND_NORMAL);
        SkelCurve_Destroy(play, &this->skelCurve);
        return;
    }

    SkelCurve_Destroy(play, &this->skelCurve);
    if (thisx->params != MAGIC_WIND_ROOM_RESET) {
        Magic_Reset(play);
    }
    LOG_STRING_T("消滅", "Disappearance", "../z_magic_wind.c", 505);
}

void MagicWind_UpdateAlpha(f32 alpha) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(sAlphaUpdVals); i++) {
        sCylinderVtx[sAlphaUpdVals[i]].n.a = alpha * 255.0f;
    }
}

void MagicWind_WaitForTimer(MagicWind* this, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (this->timer > 0) {
        this->timer--;
        return;
    }

    LOG_STRING_T("表示開始", "Start displaying", "../z_magic_wind.c", 539);
    Player_PlaySfx(player, NA_SE_PL_MAGIC_WIND_NORMAL);
    MagicWind_UpdateAlpha(1.0f);
    MagicWind_SetupAction(this, MagicWind_Grow);
    SkelCurve_Update(play, &this->skelCurve);
}

void MagicWind_Grow(MagicWind* this, PlayState* play) {
    if (SkelCurve_Update(play, &this->skelCurve)) {
        MagicWind_SetupAction(this, MagicWind_WaitAtFullSize);
        this->timer = 50;
    }
}

void MagicWind_WaitAtFullSize(MagicWind* this, PlayState* play) {
    if (this->timer > 0) {
        this->timer--;
    } else {
        MagicWind_SetupAction(this, MagicWind_FadeOut);
        this->timer = 30;
    }
}

void MagicWind_FadeOut(MagicWind* this, PlayState* play) {
    if (this->timer > 0) {
        MagicWind_UpdateAlpha((f32)this->timer * (1.0f / 30.0f));
        this->timer--;
    } else {
        Actor_Kill(&this->actor);
    }
}

void MagicWind_Shrink(MagicWind* this, PlayState* play) {
    if (SkelCurve_Update(play, &this->skelCurve)) {
        Actor_Kill(&this->actor);
    }
}

void MagicWind_Update(Actor* thisx, PlayState* play) {
    MagicWind* this = (MagicWind*)thisx;

    if ((thisx->params == MAGIC_WIND_ROOM_RESET) || (thisx->params == MAGIC_WIND_COATING) ||
        (thisx->params == MAGIC_WIND_LINK_RESET)) {
        this->actionFunc(this, play);
        return;
    }

    // Preserve the vanilla spell's ocarina cancellation behavior.
    //! @bug This condition is too broad, the actor will also be killed by warp songs. But warp songs do not use an
    //! actor which uses `ACTOROVL_ALLOC_ABSOLUTE`. There is no reason to kill the actor in this case.
    if ((play->msgCtx.msgMode == MSGMODE_OCARINA_CORRECT_PLAYBACK) || (play->msgCtx.msgMode == MSGMODE_SONG_PLAYED)) {
        Actor_Kill(thisx);
        return;
    }

    this->actionFunc(this, play);
}

s32 MagicWind_OverrideLimbDraw(PlayState* play, SkelCurve* skelCurve, s32 limbIndex, void* thisx) {
    s32 pad;

    OPEN_DISPS(play->state.gfxCtx, "../z_magic_wind.c", 615);

    if (limbIndex == 1) {
        gSPSegment(POLY_XLU_DISP++, 8,
                   Gfx_TwoTexScroll(play->state.gfxCtx, G_TX_RENDERTILE, (play->state.frames * 9) & 0xFF,
                                    0xFF - ((play->state.frames * 0xF) & 0xFF), 0x40, 0x40, 1,
                                    (play->state.frames * 0xF) & 0xFF, 0xFF - ((play->state.frames * 0x1E) & 0xFF),
                                    0x40, 0x40));

    } else if (limbIndex == 2) {
        gSPSegment(POLY_XLU_DISP++, 9,
                   Gfx_TwoTexScroll(play->state.gfxCtx, G_TX_RENDERTILE, (play->state.frames * 3) & 0xFF,
                                    0xFF - ((play->state.frames * 5) & 0xFF), 0x40, 0x40, 1,
                                    (play->state.frames * 6) & 0xFF, 0xFF - ((play->state.frames * 0xA) & 0xFF), 0x40,
                                    0x40));
    }

    CLOSE_DISPS(play->state.gfxCtx, "../z_magic_wind.c", 646);

    return true;
}

static f32 MagicWind_GetResetAlpha(MagicWind* this) {
    if (this->actor.params == MAGIC_WIND_LINK_RESET) {
        return this->windVolume;
    }

    if (this->resetAge <= HOB_RESET_TOTAL_FRAMES - HOB_RESET_CYLINDER_FADE_FRAMES) {
        return 1.0f;
    }

    return (f32)(HOB_RESET_TOTAL_FRAMES - this->resetAge) / HOB_RESET_CYLINDER_FADE_FRAMES;
}

static Vtx* MagicWind_CreateResetVertices(MagicWind* this, PlayState* play) {
    Vtx* vertices = GRAPH_ALLOC(play->state.gfxCtx, sizeof(sCylinderVtx));
    f32 alpha = MagicWind_GetResetAlpha(this);
    s32 i;

    for (i = 0; i < ARRAY_COUNT(sCylinderVtx); i++) {
        vertices[i] = sCylinderVtx[i];
    }

    for (i = 0; i < ARRAY_COUNT(sAlphaUpdVals); i++) {
        vertices[sAlphaUpdVals[i]].n.a = alpha * 255.0f;
    }

    return vertices;
}

// Copy the original display list into frame-owned graphics memory and rebase
// its vertex loads onto the per-instance copy. Never modify the overlay assets.
static Gfx* MagicWind_CopyResetDList(PlayState* play, Gfx* original, s32 count, Vtx* vertices) {
    Gfx* copy = GRAPH_ALLOC(play->state.gfxCtx, count * sizeof(Gfx));
    u32 base = SEGMENT_OFFSET(sCylinderVtx);
    u32 offset;
    s32 i;

    for (i = 0; i < count; i++) {
        copy[i] = original[i];
        if ((copy[i].words.w0 >> 24) == G_VTX) {
            offset = SEGMENT_OFFSET(copy[i].words.w1) - base;
            if (offset < sizeof(sCylinderVtx)) {
                copy[i].words.w1 = (u32)((u8*)vertices + offset);
            }
        }
    }

    return copy;
}

static void MagicWind_DrawResetAt(MagicWind* this, PlayState* play, SkelCurve* skelCurve, Vec3f* pos) {
    Matrix_Push();
    Matrix_Translate(pos->x, pos->y, pos->z, MTXMODE_NEW);
    Matrix_Scale(0.02f, 0.005f, 0.02f, MTXMODE_APPLY);
    SkelCurve_Draw(&this->actor, play, skelCurve, MagicWind_OverrideLimbDraw, NULL, 1, NULL);
    Matrix_Pop();
}

static void MagicWind_DrawRoomReset(MagicWind* this, PlayState* play) {
    // The extracted vanilla skeleton contains three limbs: root, inner and outer.
    SkelCurve resetSkelCurve = this->skelCurve;
    SkelCurveLimb limbCopies[3];
    SkelCurveLimb* limbPointers[3];
    SkelCurveLimb* original;
    Vtx* vertices;
    Gfx* inner;
    Gfx* outer;
    s32 i;
    s32 j;

    if ((resetSkelCurve.limbCount != ARRAY_COUNT(limbCopies)) ||
        (resetSkelCurve.jointTable == NULL)) {
        return;
    }

    vertices = MagicWind_CreateResetVertices(this, play);
    inner = MagicWind_CopyResetDList(play, sInnerCylinderDL, ARRAY_COUNT(sInnerCylinderDL), vertices);
    outer = MagicWind_CopyResetDList(play, sOuterCylinderDL, ARRAY_COUNT(sOuterCylinderDL), vertices);

    // Only the CPU traverses these temporary limb copies. The display lists
    // and vertices that the RSP reads remain in frame-owned graphics memory.
    for (i = 0; i < ARRAY_COUNT(limbCopies); i++) {
        original = SEGMENTED_TO_VIRTUAL(resetSkelCurve.skeleton[i]);
        limbCopies[i] = *original;

        for (j = 0; j < ARRAY_COUNT(original->dList); j++) {
            if (original->dList[j] == NULL) {
                continue;
            }

            if (SEGMENTED_TO_VIRTUAL(original->dList[j]) == (void*)sInnerCylinderDL) {
                limbCopies[i].dList[j] = inner;
            } else if (SEGMENTED_TO_VIRTUAL(original->dList[j]) == (void*)sOuterCylinderDL) {
                limbCopies[i].dList[j] = outer;
            }
        }

        limbPointers[i] = &limbCopies[i];
    }
    resetSkelCurve.skeleton = limbPointers;

    if (this->actor.params == MAGIC_WIND_LINK_RESET) {
        // Keep the vanilla actor matrix. Only blocks need the custom cylinder scale.
        SkelCurve_Draw(&this->actor, play, &resetSkelCurve, MagicWind_OverrideLimbDraw, NULL, 1, NULL);
        return;
    }

    MagicWind_DrawResetAt(this, play, &resetSkelCurve, &this->actor.world.pos);
    if (Math_Vec3f_DistXYZ(&this->actor.world.pos, &this->resetHome) > 1.0f) {
        MagicWind_DrawResetAt(this, play, &resetSkelCurve, &this->resetHome);
    }
}

static u8 MagicWind_GetCoatingAlpha(MagicWind* this) {
    f32 ratio = 1.0f;

    if (this->resetAge < HOB_RESET_COATING_GROW_FRAMES) {
        ratio = (f32)this->resetAge / HOB_RESET_COATING_GROW_FRAMES;
    } else if (this->resetAge > HOB_RESET_TOTAL_FRAMES - HOB_RESET_COATING_FADE_FRAMES) {
        ratio = (f32)(HOB_RESET_TOTAL_FRAMES - this->resetAge) / HOB_RESET_COATING_FADE_FRAMES;
    }

    return ratio * HOB_RESET_COATING_ALPHA;
}

static void MagicWind_DrawCoating(MagicWind* this, PlayState* play) {
    Actor* parent = this->actor.parent;
    BgIceGeneric* block;
    GraphicsContext* gfxCtx = play->state.gfxCtx;
    u8 alpha = MagicWind_GetCoatingAlpha(this);
    u32 frame = play->gameplayFrames;
    s32 i;

    if ((parent == NULL) || (parent->update == NULL) || (alpha == 0)) {
        return;
    }

    // A fast-falling block may be hidden while waiting for synchronized relocate.
    // Hide its shell as well, using the same stopping depth as the block.
    if (parent->id == ACTOR_BG_ICE_GENERIC) {
        block = (BgIceGeneric*)parent;
        if ((block->resetSinkTimer > 0) && (parent->world.pos.y <= block->targetPos.y - HOB_RESET_SINK_DEPTH)) {
            return;
        }
    } else if (parent->id == ACTOR_BG_ICE_RED) {
        if (((BgIceRed*)parent)->state != RED_ICE_RISING) {
            return;
        }
    }

    OPEN_DISPS(gfxCtx, __FILE__, __LINE__);

    POLY_XLU_DISP = Gfx_SetupDL(POLY_XLU_DISP, SETUPDL_25);

    // Read the parent's final position for this frame, including relocation.
    Matrix_Push();
    Matrix_Translate(parent->world.pos.x, parent->world.pos.y, parent->world.pos.z, MTXMODE_NEW);
    if (parent->id == ACTOR_BG_ICE_GENERIC) {
        // Scale around y = -2 so both faces keep two units of clearance.
        f32 shellScale = (((BgIceGeneric*)parent)->height + 4.0f) / (ICE_BLOCK_HEIGHT + 4.0f);

        Matrix_Translate(0.0f, 2.0f * (shellScale - 1.0f), 0.0f, MTXMODE_APPLY);
        Matrix_Scale(1.0f, shellScale, 1.0f, MTXMODE_APPLY);
    }
    MATRIX_FINALIZE_AND_LOAD(POLY_XLU_DISP++, gfxCtx, __FILE__, __LINE__);

    gDPPipeSync(POLY_XLU_DISP++);
    gDPSetCycleType(POLY_XLU_DISP++, G_CYC_2CYCLE);
    gDPSetTextureLUT(POLY_XLU_DISP++, G_TT_NONE);
    gDPSetPrimColor(POLY_XLU_DISP++, 0, 128, 225, 255, 190, alpha);
    gDPSetEnvColor(POLY_XLU_DISP++, 100, 200, 0, 255);

    // Both scrolling tiles read the same original 64 x 64 I8 Farore texture.
    gDPLoadTextureBlock(POLY_XLU_DISP++, sTex, G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
                        G_TX_WRAP, G_TX_WRAP, 6, 6, G_TX_NOLOD, G_TX_NOLOD);
    gDPTileSync(POLY_XLU_DISP++);
    gDPSetTile(POLY_XLU_DISP++, G_IM_FMT_I, G_IM_SIZ_8b, 8, 0, 1, 0,
               G_TX_WRAP, 6, 0, G_TX_WRAP, 6, 0);

    gSPSegment(POLY_XLU_DISP++, 8,
               Gfx_TwoTexScroll(gfxCtx, G_TX_RENDERTILE, (frame * 9) & 0xFF,
                                0xFF - ((frame * 15) & 0xFF), 64, 64, 1,
                                (frame * 15) & 0xFF, 0xFF - ((frame * 30) & 0xFF), 64, 64));
    gSPDisplayList(POLY_XLU_DISP++, 0x08000000);

    gDPPipeSync(POLY_XLU_DISP++);
    gDPSetCombineLERP(POLY_XLU_DISP++,
                      TEXEL0, TEXEL1, PRIM_LOD_FRAC, TEXEL1,
                      TEXEL0, TEXEL1, PRIM_LOD_FRAC, TEXEL1,
                      PRIMITIVE, ENVIRONMENT, COMBINED, ENVIRONMENT,
                      COMBINED, 0, PRIMITIVE, 0);
    gDPSetRenderMode(POLY_XLU_DISP++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_XLU_SURF2);

    gSPClearGeometryMode(POLY_XLU_DISP++, G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_CULL_FRONT);
    gSPSetGeometryMode(POLY_XLU_DISP++, G_CULL_BACK | G_FOG);
    gSPTexture(POLY_XLU_DISP++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);

    gSPVertex(POLY_XLU_DISP++, sCoatingVtx, ARRAY_COUNT(sCoatingVtx), 0);
    for (i = 0; i < ARRAY_COUNT(sCoatingVtx); i += 4) {
        gSP2Triangles(POLY_XLU_DISP++, i, i + 1, i + 2, 0, i, i + 2, i + 3, 0);
    }

    Matrix_Pop();
    CLOSE_DISPS(gfxCtx, __FILE__, __LINE__);
}

void MagicWind_Draw(Actor* thisx, PlayState* play) {
    GraphicsContext* gfxCtx = play->state.gfxCtx;
    MagicWind* this = (MagicWind*)thisx;

    if ((thisx->params == MAGIC_WIND_LINK_RESET) && (this->windVolume == 0.0f)) {
        return;
    }

    OPEN_DISPS(gfxCtx, "../z_magic_wind.c", 661);

    if (thisx->params == MAGIC_WIND_COATING) {
        MagicWind_DrawCoating(this, play);
    } else if ((thisx->params == MAGIC_WIND_ROOM_RESET) || (thisx->params == MAGIC_WIND_LINK_RESET)) {
        POLY_XLU_DISP = Gfx_SetupDL(POLY_XLU_DISP, SETUPDL_25);
        MagicWind_DrawRoomReset(this, play);
    } else if (this->actionFunc != MagicWind_WaitForTimer) {
        POLY_XLU_DISP = Gfx_SetupDL(POLY_XLU_DISP, SETUPDL_25);
        SkelCurve_Draw(&this->actor, play, &this->skelCurve, MagicWind_OverrideLimbDraw, NULL, 1, NULL);
    }

    CLOSE_DISPS(gfxCtx, "../z_magic_wind.c", 673);
}
