/*
 * Hero of Blocks
 * Zoraban Girl
 */

#include "z_en_zoraban_girl.h"

#include "gfx.h"
#include "gfx_setupdl.h"
#include "segmented_address.h"
#include "play_state.h"
#include "message.h"
#include "rand.h"
#include "player.h"

#include "assets/objects/object_zoraban_girl/zoraban_girl_model.h"
#include "assets/objects/object_zoraban_girl/zoraban_girl_idle.h"

#define FLAGS (ACTOR_FLAG_ATTENTION_ENABLED | \
               ACTOR_FLAG_FRIENDLY | \
               ACTOR_FLAG_UPDATE_CULLING_DISABLED | \
               ACTOR_FLAG_DRAW_CULLING_DISABLED)

void EnZorabanGirl_Init(Actor* thisx, PlayState* play);
void EnZorabanGirl_Destroy(Actor* thisx, PlayState* play);
void EnZorabanGirl_Update(Actor* thisx, PlayState* play);
void EnZorabanGirl_Draw(Actor* thisx, PlayState* play);

ActorProfile En_Zoraban_Girl_Profile = {
    ACTOR_EN_ZORABAN_GIRL,
    ACTORCAT_NPC,
    FLAGS,
    OBJECT_ZORABAN_GIRL,
    sizeof(EnZorabanGirl),
    EnZorabanGirl_Init,
    EnZorabanGirl_Destroy,
    EnZorabanGirl_Update,
    EnZorabanGirl_Draw,
};

// Physical collision.
static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_NONE,
        AT_NONE,
        AC_NONE,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_2,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0, HIT_SPECIAL_EFFECT_NONE, 0 },
        { 0, HIT_BACKLASH_NONE, 0 },
        ATELEM_NONE,
        ACELEM_NONE,
        OCELEM_ON,
    },
    { 18, 60, 0, { 0, 0, 0 } },
};

// Eye texture library.
static void* sEyeTextures[] = {
    gZorabanGirlSkel_treasure_cheat_shop_gal_eye_open_up_ci8_ci8,
    gZorabanGirlSkel_treasure_cheat_shop_gal_eye_half_up_ci8_ci8,
    gZorabanGirlSkel_treasure_cheat_shop_gal_eye_closed_ci8_ci8,
    gZorabanGirlSkel_treasure_cheat_shop_gal_eye_open_down_ci8_ci8,
    gZorabanGirlSkel_treasure_cheat_shop_gal_eye_half_down_ci8_ci8,
};

// Blink sequence: open, half, closed, half.
static s16 sBlinkSequence[] = { 0, 1, 2, 1 };

static void EnZorabanGirl_UpdateEyes(EnZorabanGirl* this) {
    if (this->blinkTimer > 0) {
        this->blinkTimer--;
    }

    if (this->blinkTimer == 0) {
        this->blinkPhase = (this->blinkPhase + 1) % 4;
        this->eyeIndex = sBlinkSequence[this->blinkPhase];

        if (this->blinkPhase == 0) {
            this->blinkTimer = 30 + (s16)Rand_ZeroFloat(50.0f);
        } else {
            this->blinkTimer = 2;
        }
    }
}

void EnZorabanGirl_Init(Actor* thisx, PlayState* play) {
    EnZorabanGirl* this = (EnZorabanGirl*)thisx;

    // Model scale and shadow.
    Actor_SetScale(&this->actor, 0.01f);
    ActorShape_Init(&this->actor.shape, 0.0f,
                    ActorShadow_DrawCircle, 20.0f);

    // Skeleton and idle animation.
    SkelAnime_InitFlex(
        play,
        &this->skelAnime,
        &gZorabanGirlSkel,
        &gZorabanGirlSkelObject_bg_anim_009890Anim,
        this->jointTable,
        this->morphTable,
        ZORABAN_GIRL_LIMB_COUNT
    );

    // Collision.
    Collider_InitCylinder(play, &this->collider);
    Collider_SetCylinder(play, &this->collider,
                         &this->actor, &sCylinderInit);

    this->actor.colChkInfo.mass = MASS_IMMOVABLE;

    // Eyes.
    this->eyeIndex = 0;
    this->blinkPhase = 0;
    this->blinkTimer = 40;

    // Targeting and dialogue.
    this->actor.attentionRangeType = ATTENTION_RANGE_1;
    this->actor.textId = 0x7600;

    Actor_SetFocus(&this->actor, 60.0f);
}

void EnZorabanGirl_Destroy(Actor* thisx, PlayState* play) {
    EnZorabanGirl* this = (EnZorabanGirl*)thisx;

    Collider_DestroyCylinder(play, &this->collider);
}

void EnZorabanGirl_Update(Actor* thisx, PlayState* play) {
    EnZorabanGirl* this = (EnZorabanGirl*)thisx;

    // Animation and eyes.
    SkelAnime_Update(&this->skelAnime);
    EnZorabanGirl_UpdateEyes(this);

    // Background collision.
    Actor_UpdateBgCheckInfo(
        play, &this->actor,
        0.0f, 0.0f, 0.0f,
        UPDBGCHECKINFO_FLAG_2
    );

    // Actor collision.
    Collider_UpdateCylinder(&this->actor, &this->collider);
    CollisionCheck_SetOC(play, &play->colChkCtx,
                         &this->collider.base);

    // Targeting.
    Actor_SetFocus(&this->actor, 60.0f);

    // Head tracking.
    this->interactInfo.trackPos = GET_PLAYER(play)->actor.focus.pos;
    this->interactInfo.yOffset = 60.0f;

    if (this->actor.xzDistToPlayer < 150.0f) {
        Npc_TrackPoint(&this->actor, &this->interactInfo,
                       12, NPC_TRACKING_HEAD);
    } else {
        Npc_TrackPoint(&this->actor, &this->interactInfo,
                       12, NPC_TRACKING_NONE);
    }

    // Dialogue.
    if (!Actor_TalkOfferAccepted(&this->actor, play) &&
        Message_GetState(&play->msgCtx) == TEXT_STATE_NONE) {

        this->actor.textId = 0x7600;
        Actor_OfferTalk(&this->actor, play, 100.0f);
    }
}

// Apply head tracking on top of the current animation.
static s32 EnZorabanGirl_OverrideLimbDraw(
    PlayState* play, s32 limbIndex, Gfx** dList,
    Vec3f* pos, Vec3s* rot, void* thisx
) {
    EnZorabanGirl* this = (EnZorabanGirl*)thisx;

    // Head limb.
    if (limbIndex == 5) {
        rot->x += this->interactInfo.headRot.y;
        rot->z += this->interactInfo.headRot.x;
    }

    return false;
}

void EnZorabanGirl_Draw(Actor* thisx, PlayState* play) {
    EnZorabanGirl* this = (EnZorabanGirl*)thisx;

    OPEN_DISPS(play->state.gfxCtx, __FILE__, __LINE__);

    Gfx_SetupDL_25Opa(play->state.gfxCtx);

    // Dynamic eye texture.
    gSPSegment(
        POLY_OPA_DISP++,
        0x08,
        SEGMENTED_TO_VIRTUAL(sEyeTextures[this->eyeIndex])
    );

    SkelAnime_DrawFlexOpa(
        play,
        this->skelAnime.skeleton,
        this->skelAnime.jointTable,
        this->skelAnime.dListCount,
        EnZorabanGirl_OverrideLimbDraw,
        NULL,
        this
    );

    CLOSE_DISPS(play->state.gfxCtx, __FILE__, __LINE__);
}