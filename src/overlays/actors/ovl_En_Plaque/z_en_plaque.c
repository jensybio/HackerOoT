/*
 * File: z_en_plaque.c
 * Overlay: ovl_En_Plaque
 * Description: Custom Actor
 */

#include "z_en_plaque.h"

#include "play_state.h"
#include "assets/objects/object_plaque/object_plaque.h"
#include "item.h"


#define FLAGS (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY | ACTOR_FLAG_LOCK_ON_DISABLED)

void En_Plaque_Init(Actor* thisx, PlayState* play);
void En_Plaque_Destroy(Actor* thisx, PlayState* play);
void En_Plaque_Update(Actor* thisx, PlayState* play);
void En_Plaque_Draw(Actor* thisx, PlayState* play);

void En_Plaque_DoNothing(En_Plaque* this, PlayState* play);

ActorProfile En_Plaque_Profile = {
    ACTOR_EN_PLAQUE,
    ACTORCAT_ITEMACTION,
    FLAGS,
    OBJECT_PLAQUE,
    sizeof(En_Plaque),
    (ActorFunc)En_Plaque_Init,
    (ActorFunc)En_Plaque_Destroy,
    (ActorFunc)En_Plaque_Update,
    (ActorFunc)En_Plaque_Draw,
};

void En_Plaque_Init(Actor* thisx, PlayState* play) {
    En_Plaque* this = (En_Plaque*)thisx;

    Actor_SetScale(thisx, 0.1f);
    Actor_SetFocus(thisx, 0.0f);

    thisx->textId = (u16)thisx->params;

    this->actionFunc = En_Plaque_DoNothing;
}

void En_Plaque_Destroy(Actor* thisx, PlayState* play) {
    En_Plaque* this = (En_Plaque*)thisx;
}

void En_Plaque_Update(Actor* thisx, PlayState* play) {
    En_Plaque* this = (En_Plaque*)thisx;

    this->actionFunc(this, play);
}

void En_Plaque_Draw(Actor* thisx, PlayState* play) {
    Gfx_DrawDListOpa(play, Plaque);
}

void En_Plaque_DoNothing(En_Plaque* this, PlayState* play) {
    if (Actor_TalkOfferAccepted(&this->actor, play)) {
        return;
    }

    if (Player_IsFacingActor(&this->actor, 0x4000, play)) {
        Actor_OfferTalkExchange(&this->actor, play, 40.0f, 100.0f, EXCH_ITEM_NONE);
    }

}
