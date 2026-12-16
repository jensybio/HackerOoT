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

static u8 sAlphaUpdVals[] = {
    0x00, 0x03, 0x04, 0x07, 0x09, 0x0A, 0x0D, 0x0F, 0x11, 0x12, 0x15, 0x16, 0x19, 0x1B, 0x1C, 0x1F, 0x21, 0x23,
};

void MagicWind_SetupAction(MagicWind* this, MagicWindFunc actionFunc) {
    this->actionFunc = actionFunc;
}

// The paired cylinders share an animation but have independent world positions.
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

void MagicWind_Init(Actor* thisx, PlayState* play) {
    MagicWind* this = (MagicWind*)thisx;
    Player* player = GET_PLAYER(play);

    if (!SkelCurve_Init(play, &this->skelCurve, &sSkel, &sAnim)) {
        PRINTF(T("Magic_Wind_Actor_ct():コンストラクト失敗\n", "Magic_Wind_Actor_ct(): Construct failed\n"));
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

    if (thisx->params == MAGIC_WIND_ROOM_RESET) {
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
    Matrix_Scale(0.014f, 0.005f, 0.014f, MTXMODE_APPLY);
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

    MagicWind_DrawResetAt(this, play, &resetSkelCurve, &this->actor.world.pos);
    if (Math_Vec3f_DistXYZ(&this->actor.world.pos, &this->resetHome) > 1.0f) {
        MagicWind_DrawResetAt(this, play, &resetSkelCurve, &this->resetHome);
    }
}

void MagicWind_Draw(Actor* thisx, PlayState* play) {
    GraphicsContext* gfxCtx = play->state.gfxCtx;
    MagicWind* this = (MagicWind*)thisx;

    OPEN_DISPS(gfxCtx, "../z_magic_wind.c", 661);

    if (thisx->params == MAGIC_WIND_ROOM_RESET) {
        POLY_XLU_DISP = Gfx_SetupDL(POLY_XLU_DISP, SETUPDL_25);
        MagicWind_DrawRoomReset(this, play);
    } else if (this->actionFunc != MagicWind_WaitForTimer) {
        POLY_XLU_DISP = Gfx_SetupDL(POLY_XLU_DISP, SETUPDL_25);
        SkelCurve_Draw(&this->actor, play, &this->skelCurve, MagicWind_OverrideLimbDraw, NULL, 1, NULL);
    }

    CLOSE_DISPS(gfxCtx, "../z_magic_wind.c", 673);
}
