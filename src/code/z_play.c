#include "libc64/malloc.h"
#include "libc64/qrand.h"
#include "libu64/debug.h"
#include "array_count.h"
#include "buffers.h"
#include "color.h"
#include "controller.h"
#include "fault.h"
#include "config.h"
#include "file_select_state.h"
#include "gfx.h"
#include "gfxalloc.h"
#include "kaleido_manager.h"
#include "letterbox.h"
#include "line_numbers.h"
#if PLATFORM_N64
#include "n64dd.h"
#endif
#include "one_point_cutscene.h"
#include "printf.h"
#include "quake.h"
#include "regs.h"
#include "rumble.h"
#include "segmented_address.h"
#include "sequence.h"
#include "sfx.h"
#include "sys_math3d.h"
#include "sys_matrix.h"
#include "terminal.h"
#include "title_setup_state.h"
#include "transition_circle.h"
#include "transition_fade.h"
#include "transition_tile.h"
#include "transition_triforce.h"
#include "transition_wipe.h"
#include "translation.h"
#include "versions.h"
#include "z_actor_dlftbls.h"
#include "zelda_arena.h"
#include "audio.h"
#include "cutscene_flags.h"
#include "debug_display.h"
#include "effect.h"
#include "frame_advance.h"
#include "light.h"
#include "play_state.h"
#include "player.h"
#include "save.h"
#include "vis.h"
#include "occlusionplanes.h"
#include "libu64/gfxprint.h"
#include "debug.h"
#include "animated_materials.h"
#include "hob_debug.h"
#include "hob_audio_debug.h"
#include "hob_reset.h"
#include "gfx_setupdl.h"
#include "assets/objects/gameplay_keep/gameplay_keep.h"
#include "seqcmd.h"

#if CAN_INCLUDE_EXAMPLE_SCENE
#include "assets/scenes/example/example_scene.h"
#endif

#pragma increment_block_number "gc-eu:224 gc-eu-mq:224 gc-jp:224 gc-jp-ce:224 gc-jp-mq:224 gc-us:224 gc-us-mq:224" \
                               "ique-cn:224 ntsc-1.0:240 ntsc-1.1:240 ntsc-1.2:240 pal-1.0:240 pal-1.1:240"

TransitionTile gTransitionTile;
s32 gTransitionTileState;
VisMono gPlayVisMono;
Color_RGBA8_u32 gVisMonoColor;

#if DEBUG_FEATURES
FaultClient D_801614B8;
#endif

s16 sTransitionFillTimer;

#if DEBUG_FEATURES
void* gDebugCutsceneScript = NULL;
UNK_TYPE D_8012D1F4 = 0; // unused
#endif

Input* D_8012D1F8 = NULL;

#if ENABLE_MM_TITLE_CARDS
// default title card info to use if there's no entry in the scene
static TitleCardInfo sDefaultTitleCard = {
    .textId = 0x9000,
    .rgba = { 140, 40, 160, 255 },
    .nextHudVisibility = HUD_VISIBILITY_NOTHING,
    .duration = 30,
    .textDelayTimer = 0,
    .textPos = { TC_TEXT_POS_X, TC_TEXT_POS_Y },
    .gradientWidth = TC_GRADIENT_WIDTH,
    .gradientHeight = TC_GRADIENT_HEIGHT,
    .alphaFadeOutIncr = TC_ALPHA_FADE_OUT_INCR,
    .alphaFadeInIncr = TC_ALPHA_FADE_IN_INCR,
};
#endif

void Play_SpawnScene(PlayState* this, s32 sceneId, s32 spawn);

// This macro prints the number "1" with a file and line number if R_ENABLE_PLAY_LOGS is enabled.
// For example, it can be used to trace the play state execution at a high level.
#if DEBUG_FEATURES
#define PLAY_LOG(line)                            \
    do {                                          \
        if (R_ENABLE_PLAY_LOGS) {                 \
            LOG_NUM("1", 1, "../z_play.c", line); \
        }                                         \
    } while (0)
#else
#define PLAY_LOG(line) (void)0
#endif

void Play_RequestViewpointBgCam(PlayState* this) {
    Camera_RequestBgCam(GET_ACTIVE_CAM(this), this->viewpoint - 1);
}

void Play_SetViewpoint(PlayState* this, s16 viewpoint) {
    ASSERT(viewpoint == VIEWPOINT_LOCKED || viewpoint == VIEWPOINT_PIVOT, "point == 1 || point == 2", "../z_play.c",
           2160);

    this->viewpoint = viewpoint;

    if ((R_SCENE_CAM_TYPE != SCENE_CAM_TYPE_FIXED_SHOP_VIEWPOINT) && (gSaveContext.save.cutsceneIndex < CS_INDEX_0)) {
        // Play a sfx when the player toggles the camera
        SFX_PLAY_CENTERED((viewpoint == VIEWPOINT_LOCKED) ? NA_SE_SY_CAMERA_ZOOM_DOWN : NA_SE_SY_CAMERA_ZOOM_UP);
    }

    Play_RequestViewpointBgCam(this);
}

/**
 * @return true if the currently set viewpoint is the same as the one provided in the argument
 */
s32 Play_CheckViewpoint(PlayState* this, s16 viewpoint) {
    return (viewpoint == this->viewpoint);
}

/**
 * If the scene is a shop, set the viewpoint that will set the bgCamIndex
 * to toggle the camera into a "browsing item selection" setting.
 */
void Play_SetShopBrowsingViewpoint(PlayState* this) {
    PRINTF("Game_play_shop_pr_vr_switch_set()\n");

    if (R_SCENE_CAM_TYPE == SCENE_CAM_TYPE_FIXED_SHOP_VIEWPOINT) {
        this->viewpoint = VIEWPOINT_PIVOT;
    }
}

void Play_SetupTransition(PlayState* this, s32 transitionType) {
    TransitionContext* transitionCtx = &this->transitionCtx;

    bzero(transitionCtx, sizeof(TransitionContext));

    transitionCtx->transitionType = transitionType;

    // circle types
    if ((transitionCtx->transitionType >> 5) == 1) {
        transitionCtx->init = TransitionCircle_Init;
        transitionCtx->destroy = TransitionCircle_Destroy;
        transitionCtx->start = TransitionCircle_Start;
        transitionCtx->isDone = TransitionCircle_IsDone;
        transitionCtx->draw = TransitionCircle_Draw;
        transitionCtx->update = TransitionCircle_Update;
        transitionCtx->setType = TransitionCircle_SetType;
        transitionCtx->setColor = TransitionCircle_SetColor;
        transitionCtx->setUnkColor = TransitionCircle_SetUnkColor;
    } else {
        switch (transitionCtx->transitionType) {
            case TRANS_TYPE_TRIFORCE:
                transitionCtx->init = TransitionTriforce_Init;
                transitionCtx->destroy = TransitionTriforce_Destroy;
                transitionCtx->start = TransitionTriforce_Start;
                transitionCtx->isDone = TransitionTriforce_IsDone;
                transitionCtx->draw = TransitionTriforce_Draw;
                transitionCtx->update = TransitionTriforce_Update;
                transitionCtx->setType = TransitionTriforce_SetType;
                transitionCtx->setColor = TransitionTriforce_SetColor;
                transitionCtx->setUnkColor = NULL;
                break;

            case TRANS_TYPE_WIPE:
            case TRANS_TYPE_WIPE_FAST:
                transitionCtx->init = TransitionWipe_Init;
                transitionCtx->destroy = TransitionWipe_Destroy;
                transitionCtx->start = TransitionWipe_Start;
                transitionCtx->isDone = TransitionWipe_IsDone;
                transitionCtx->draw = TransitionWipe_Draw;
                transitionCtx->update = TransitionWipe_Update;
                transitionCtx->setType = TransitionWipe_SetType;
                transitionCtx->setColor = TransitionWipe_SetColor;
                transitionCtx->setUnkColor = NULL;
                break;

            case TRANS_TYPE_FADE_BLACK:
            case TRANS_TYPE_FADE_WHITE:
            case TRANS_TYPE_FADE_BLACK_FAST:
            case TRANS_TYPE_FADE_WHITE_FAST:
            case TRANS_TYPE_FADE_BLACK_SLOW:
            case TRANS_TYPE_FADE_WHITE_SLOW:
            case TRANS_TYPE_FADE_WHITE_CS_DELAYED:
            case TRANS_TYPE_FADE_WHITE_INSTANT:
            case TRANS_TYPE_FADE_GREEN:
            case TRANS_TYPE_FADE_BLUE:
                transitionCtx->init = TransitionFade_Init;
                transitionCtx->destroy = TransitionFade_Destroy;
                transitionCtx->start = TransitionFade_Start;
                transitionCtx->isDone = TransitionFade_IsDone;
                transitionCtx->draw = TransitionFade_Draw;
                transitionCtx->update = TransitionFade_Update;
                transitionCtx->setType = TransitionFade_SetType;
                transitionCtx->setColor = TransitionFade_SetColor;
                transitionCtx->setUnkColor = NULL;
                break;

            case TRANS_TYPE_FILL_WHITE2:
            case TRANS_TYPE_FILL_WHITE:
                this->transitionMode = TRANS_MODE_FILL_WHITE_INIT;
                break;

            case TRANS_TYPE_INSTANT:
                this->transitionMode = TRANS_MODE_INSTANT;
                break;

            case TRANS_TYPE_FILL_BROWN:
                this->transitionMode = TRANS_MODE_FILL_BROWN_INIT;
                break;

            case TRANS_TYPE_SANDSTORM_PERSIST:
                this->transitionMode = TRANS_MODE_SANDSTORM_INIT;
                break;

            case TRANS_TYPE_SANDSTORM_END:
                this->transitionMode = TRANS_MODE_SANDSTORM_END_INIT;
                break;

            case TRANS_TYPE_CS_BLACK_FILL:
                this->transitionMode = TRANS_MODE_CS_BLACK_FILL_INIT;
                break;

            default:
                HUNGUP_AND_CRASH("../z_play.c", LN5(2263, 2266, 2269, 2272, 2282, 2287, 2290, 2293));
                break;
        }
    }
}

void func_800BC88C(PlayState* this) {
    this->transitionCtx.transitionType = -1;
}

/**
 * Set the environment fog, from parameters controlled by the environment system.
 * If a custom fog state is used at any point in drawing, the environment fog is expected to be restored afterwards.
 */
Gfx* Play_SetFog(PlayState* this, Gfx* gfx) {
    s32 fogA = 0;
    if (this->skyboxId != SKYBOX_NONE && this->lightCtx.fogNear < 980) {
        fogA = (255 * (1000 - this->lightCtx.fogNear) + 25) / 50;
        fogA = CLAMP(fogA, 0, 255);
    }
    return Gfx_SetFog(gfx, this->lightCtx.fogColor[0], this->lightCtx.fogColor[1], this->lightCtx.fogColor[2], fogA,
                      this->lightCtx.fogNear, 1000);
}

void Play_Destroy(GameState* thisx) {
    PlayState* this = (PlayState*)thisx;
    Player* player = GET_PLAYER(this);

    if (1) {}

    this->state.gfxCtx->callback = NULL;
    this->state.gfxCtx->callbackParam = NULL;

#if ENABLE_ANIMATED_MATERIALS
    if (this->sceneAnimMatCtx.stateList != NULL) {
        SYSTEM_ARENA_FREE(this->sceneAnimMatCtx.stateList);
    }

    if (this->sceneAnimMatPolyCtx.polyBackupList != NULL) {
        SYSTEM_ARENA_FREE(this->sceneAnimMatPolyCtx.polyBackupList);
    }
#endif

#if IS_MOTION_BLUR_ENABLED
    Play_DestroyMotionBlur();
#endif

    SREG(91) = 0;
    R_PAUSE_BG_PRERENDER_STATE = PAUSE_BG_PRERENDER_OFF;

    PreRender_Destroy(&this->pauseBgPreRender);
    Effect_DeleteAll(this);
    EffectSs_ClearAll(this);
    CollisionCheck_DestroyContext(this, &this->colChkCtx);

    if (gTransitionTileState == TRANS_TILE_READY) {
        TransitionTile_Destroy(&gTransitionTile);
        gTransitionTileState = TRANS_TILE_OFF;
    }

    if (this->transitionMode == TRANS_MODE_INSTANCE_RUNNING) {
        this->transitionCtx.destroy(&this->transitionCtx.instanceData);
        func_800BC88C(this);
        this->transitionMode = TRANS_MODE_OFF;
    }

    Letterbox_Destroy();
#if ENABLE_NEW_LETTERBOX
    ShrinkWindow_Destroy();
#endif
    TransitionFade_Destroy(&this->transitionFadeFlash);
    VisMono_Destroy(&gPlayVisMono);

    if (gSaveContext.save.linkAge != this->linkAgeOnLoad) {
        Inventory_SwapAgeEquipment();
        Player_SetEquipmentData(this, player);
    }

    func_80031C3C(&this->actorCtx, this);
    Interface_Destroy(this);
    KaleidoScopeCall_Destroy(this);
    KaleidoManager_Destroy();
    ZeldaArena_Cleanup();

#if PLATFORM_N64
    if ((B_80121220 != NULL) && (B_80121220->unk_14 != NULL)) {
        B_80121220->unk_14(this);
    }
#endif

#if DEBUG_FEATURES
    Fault_RemoveClient(&D_801614B8);
#endif
}

// Pending requests are promoted only at the start of a full actor update pass.
static TransitionFade sHobLinkWarpFade;
static s32 sHobRoomResetPendingRoom = -1;
static s32 sHobRoomResetActiveRoom = -1;

void Play_Init(GameState* thisx) {
    PlayState* this = (PlayState*)thisx;
    GraphicsContext* gfxCtx = this->state.gfxCtx;
    uintptr_t zAlloc;
    uintptr_t zAllocAligned;
    size_t zAllocSize;
    Player* player;
    s32 playerStartBgCamIndex;
    s32 i;
    u8 baseSceneLayer;
    s32 pad[2];

    TransitionFade_Init(&sHobLinkWarpFade);
    sHobRoomResetPendingRoom = -1;
    sHobRoomResetActiveRoom = -1;

#if ENABLE_HACKER_DEBUG
    gDebug.play = this;
    gDebug.invDebug.state = INVEDITOR_STATE_OFF;
    gDebug.invDebug.gfxCtx = this->state.gfxCtx;
    gDebug.invDebug.pauseCtx = &this->pauseCtx;
    gDebug.invDebug.elementsAlpha = 255;
#endif

    gSaveContext.showTitleCard = true;

    if (gSaveContext.save.entranceIndex == ENTR_LOAD_OPENING) {
        gSaveContext.save.entranceIndex = 0;
        this->state.running = false;
        SET_NEXT_GAMESTATE(&this->state, TitleSetup_Init, TitleSetupState);
        return;
    }

#if PLATFORM_GC && DEBUG_FEATURES
    SystemArena_Display();
#endif

    GameState_Realloc(&this->state, IS_DEBUG_HEAP_ENABLED ? 0x1D4790 : PLAY_ALLOC_SIZE);

#if PLATFORM_N64
    if ((B_80121220 != NULL) && (B_80121220->unk_10 != NULL)) {
        B_80121220->unk_10(this);
    }
#endif

    KaleidoManager_Init(this);
#if ENABLE_NEW_LETTERBOX
    ShrinkWindow_Init();
#endif
    View_Init(&this->view, gfxCtx);
    Audio_SetExtraFilter(0);
    Quake_Init();

    for (i = 0; i < ARRAY_COUNT(this->cameraPtrs); i++) {
        this->cameraPtrs[i] = NULL;
    }

    Camera_Init(&this->mainCamera, &this->view, &this->colCtx, this);
    Camera_ChangeStatus(&this->mainCamera, CAM_STAT_ACTIVE);

    for (i = 0; i < 3; i++) {
        Camera_Init(&this->subCameras[i], &this->view, &this->colCtx, this);
        Camera_ChangeStatus(&this->subCameras[i], CAM_STAT_UNK100);
    }

    this->cameraPtrs[CAM_ID_MAIN] = &this->mainCamera;
    this->cameraPtrs[CAM_ID_MAIN]->uid = 0;
    this->activeCamId = CAM_ID_MAIN;
    Camera_OverwriteStateFlags(&this->mainCamera, CAM_STATE_CHECK_BG_ALT | CAM_STATE_CHECK_WATER | CAM_STATE_CHECK_BG |
                                                      CAM_STATE_EXTERNAL_FINISHED | CAM_STATE_CAM_FUNC_FINISH |
                                                      CAM_STATE_LOCK_MODE | CAM_STATE_DISTORTION | CAM_STATE_PLAY_INIT);
    Sram_Init(&this->state, &this->sramCtx);
    Regs_InitData(this);
    Message_Init(this);
    GameOver_Init(this);
    SfxSource_InitAll(this);
    Effect_InitContext(this);
    EffectSs_InitInfo(this, 0x55);
    CollisionCheck_InitContext(this, &this->colChkCtx);
    AnimTaskQueue_Reset(&this->animTaskQueue);
    Cutscene_InitContext(this, &this->csCtx);

    if (gSaveContext.nextCutsceneIndex != NEXT_CS_INDEX_NONE) {
        gSaveContext.save.cutsceneIndex = gSaveContext.nextCutsceneIndex;
        gSaveContext.nextCutsceneIndex = NEXT_CS_INDEX_NONE;
    }

    if (gSaveContext.save.cutsceneIndex == CS_INDEX_D) {
        gSaveContext.save.cutsceneIndex = CS_INDEX_NONE;
    }

    if (gSaveContext.nextDayTime != NEXT_TIME_NONE) {
        gSaveContext.save.dayTime = gSaveContext.nextDayTime;
        gSaveContext.skyboxTime = gSaveContext.nextDayTime;
    }

    if (gSaveContext.save.dayTime > CLOCK_TIME(18, 0) || gSaveContext.save.dayTime < CLOCK_TIME(6, 30)) {
        gSaveContext.save.nightFlag = 1;
    } else {
        gSaveContext.save.nightFlag = 0;
    }

    Cutscene_HandleConditionalTriggers(this);

    if (gSaveContext.gameMode != GAMEMODE_NORMAL || gSaveContext.save.cutsceneIndex >= CS_INDEX_0) {
        gSaveContext.nayrusLoveTimer = 0;
        Magic_Reset(this);
        gSaveContext.sceneLayer = GET_CUTSCENE_LAYER(gSaveContext.save.cutsceneIndex);
    } else if (!LINK_IS_ADULT && IS_DAY) {
        gSaveContext.sceneLayer = SCENE_LAYER_CHILD_DAY;
    } else if (!LINK_IS_ADULT && !IS_DAY) {
        gSaveContext.sceneLayer = SCENE_LAYER_CHILD_NIGHT;
    } else if (LINK_IS_ADULT && IS_DAY) {
        gSaveContext.sceneLayer = SCENE_LAYER_ADULT_DAY;
    } else {
        gSaveContext.sceneLayer = SCENE_LAYER_ADULT_NIGHT;
    }

    // save the base scene layer (before accounting for the special cases below) to use later for the transition type
    baseSceneLayer = gSaveContext.sceneLayer;

    if ((gEntranceTable[((void)0, gSaveContext.save.entranceIndex)].sceneId == SCENE_HYRULE_FIELD) && !LINK_IS_ADULT &&
        !IS_CUTSCENE_LAYER) {
        if (CHECK_QUEST_ITEM(QUEST_KOKIRI_EMERALD) && CHECK_QUEST_ITEM(QUEST_GORON_RUBY) &&
            CHECK_QUEST_ITEM(QUEST_ZORA_SAPPHIRE)) {
            gSaveContext.sceneLayer = 1;
        } else {
            gSaveContext.sceneLayer = 0;
        }
    } else if ((gEntranceTable[((void)0, gSaveContext.save.entranceIndex)].sceneId == SCENE_KOKIRI_FOREST) &&
               LINK_IS_ADULT && !IS_CUTSCENE_LAYER) {
        gSaveContext.sceneLayer = GET_EVENTCHKINF(EVENTCHKINF_48) ? 3 : 2;
    }

    // Hero of Blocks: Restore the Zora region.
if ((gEntranceTable[gSaveContext.save.entranceIndex].sceneId == SCENE_ZORAS_DOMAIN ||
     gEntranceTable[gSaveContext.save.entranceIndex].sceneId == SCENE_ZORAS_FOUNTAIN) &&
    !IS_CUTSCENE_LAYER) {
    gSaveContext.sceneLayer = IS_DAY ? SCENE_LAYER_CHILD_DAY : SCENE_LAYER_CHILD_NIGHT;
}

#if ENABLE_CUTSCENE_IMPROVEMENTS
    // initialize default values to avoid issues
    CutsceneManager_Init(this, NULL, 0);
#endif

    Play_SpawnScene(
        this, gEntranceTable[((void)0, gSaveContext.save.entranceIndex) + ((void)0, gSaveContext.sceneLayer)].sceneId,
        gEntranceTable[((void)0, gSaveContext.save.entranceIndex) + ((void)0, gSaveContext.sceneLayer)].spawn);

    PRINTF("\nSCENE_NO=%d COUNTER=%d\n", ((void)0, gSaveContext.save.entranceIndex), gSaveContext.sceneLayer);

#if PLATFORM_N64
    if ((B_80121220 != NULL && B_80121220->unk_54 != NULL && B_80121220->unk_54(this))) {
    } else {
        Cutscene_HandleEntranceTriggers(this);
    }
#else
    Cutscene_HandleEntranceTriggers(this);
#endif

    KaleidoScopeCall_Init(this);
    Interface_Init(this);

#if IS_MOTION_BLUR_ENABLED
    Play_InitMotionBlur(this);
#endif

    if (gSaveContext.nextDayTime != NEXT_TIME_NONE) {
        if (gSaveContext.nextDayTime == NEXT_TIME_DAY) {
            gSaveContext.save.totalDays++;
            gSaveContext.save.bgsDayCount++;
            gSaveContext.dogIsLost = true;

            if (Inventory_ReplaceItem(this, ITEM_WEIRD_EGG, ITEM_CHICKEN) ||
                Inventory_ReplaceItem(this, ITEM_POCKET_EGG, ITEM_POCKET_CUCCO)) {
                Message_StartTextbox(this, 0x3066, NULL);
            }

            gSaveContext.nextDayTime = NEXT_TIME_DAY_SET;
        } else {
            gSaveContext.nextDayTime = NEXT_TIME_NIGHT_SET;
        }
    }

    SREG(91) = -1;
    R_PAUSE_BG_PRERENDER_STATE = PAUSE_BG_PRERENDER_OFF;
    PreRender_Init(&this->pauseBgPreRender);
    PreRender_SetValuesSave(&this->pauseBgPreRender, SCREEN_WIDTH, SCREEN_HEIGHT, NULL, NULL, NULL);
    PreRender_SetValues(&this->pauseBgPreRender, SCREEN_WIDTH, SCREEN_HEIGHT, NULL, NULL);
    gTransitionTileState = TRANS_TILE_OFF;
    this->transitionMode = TRANS_MODE_OFF;

#if ARE_FRAMERATE_OPTIONS_ENABLED
    FrameAdvance_Init(&this->frameAdvCtx);
#endif

    Rand_Seed((u32)osGetTime());
    Matrix_Init(&this->state);
    this->state.main = Play_Main;
    this->state.destroy = Play_Destroy;
    this->transitionTrigger = TRANS_TRIGGER_END;
    this->unk_11E16 = 0xFF;
    this->bgCoverAlpha = 0;
    this->haltAllActors = false;

    if (gSaveContext.gameMode != GAMEMODE_TITLE_SCREEN) {
        if (gSaveContext.nextTransitionType == TRANS_NEXT_TYPE_DEFAULT) {
            this->transitionType = ENTRANCE_INFO_END_TRANS_TYPE(
                gEntranceTable[((void)0, gSaveContext.save.entranceIndex) + baseSceneLayer].field);
        } else {
            this->transitionType = gSaveContext.nextTransitionType;
            gSaveContext.nextTransitionType = TRANS_NEXT_TYPE_DEFAULT;
        }
    } else {
        this->transitionType = TRANS_TYPE_FADE_BLACK_SLOW;
    }

    Letterbox_Init();
    TransitionFade_Init(&this->transitionFadeFlash);
    TransitionFade_SetType(&this->transitionFadeFlash, TRANS_INSTANCE_TYPE_FADE_FLASH);
    TransitionFade_SetColor(&this->transitionFadeFlash, RGBA8(160, 160, 160, 255));
    TransitionFade_Start(&this->transitionFadeFlash);
    VisMono_Init(&gPlayVisMono);
    gVisMonoColor.a = 0;
    CutsceneFlags_UnsetAll(this);

    PRINTF("ZELDA ALLOC SIZE=%x\n", THA_GetRemaining(&this->state.tha));
    zAllocSize = THA_GetRemaining(&this->state.tha);
    zAlloc = (uintptr_t)GAME_STATE_ALLOC(&this->state, zAllocSize, "../z_play.c", 2918);
    zAllocAligned = (zAlloc + 8) & ~0xF;
    ZeldaArena_Init((void*)zAllocAligned, zAllocSize - (zAllocAligned - zAlloc));
    PRINTF(T("ゼルダヒープ %08x-%08x\n", "Zelda Heap %08x-%08x\n"), zAllocAligned,
           (u8*)zAllocAligned + zAllocSize - (s32)(zAllocAligned - zAlloc));

#if PLATFORM_GC && DEBUG_FEATURES
    Fault_AddClient(&D_801614B8, ZeldaArena_Display, NULL, NULL);
#endif

    Actor_InitContext(this, &this->actorCtx, this->playerEntry);

    // Busyloop until the room loads
    while (!Room_ProcessRoomRequest(this, &this->roomCtx)) {
        ; // Empty Loop
    }

    player = GET_PLAYER(this);
    Camera_InitDataUsingPlayer(&this->mainCamera, player);
    Camera_RequestMode(&this->mainCamera, CAM_MODE_NORMAL);

    playerStartBgCamIndex = PLAYER_GET_START_BG_CAM_INDEX(&player->actor);

#if ENABLE_CUTSCENE_IMPROVEMENTS
    if (playerStartBgCamIndex != PLAYER_START_BG_CAM_DEFAULT) {
        if (this->actorCsUsed) {
            Camera_ChangeActorCsCamIndex(&this->mainCamera, playerStartBgCamIndex);
        } else {
            Camera_RequestBgCam(&this->mainCamera, playerStartBgCamIndex);
        }
    }

    CutsceneManager_StoreCamera(&this->mainCamera);
#else
    if (playerStartBgCamIndex != PLAYER_START_BG_CAM_DEFAULT) {
        PRINTF("player has start camera ID (" VT_FGCOL(BLUE) "%d" VT_RST ")\n", playerStartBgCamIndex);
        Camera_RequestBgCam(&this->mainCamera, playerStartBgCamIndex);
    }
#endif

    if (R_SCENE_CAM_TYPE == SCENE_CAM_TYPE_FIXED_TOGGLE_VIEWPOINT) {
        this->viewpoint = VIEWPOINT_PIVOT;
    } else if (R_SCENE_CAM_TYPE == SCENE_CAM_TYPE_FIXED_SHOP_VIEWPOINT) {
        this->viewpoint = VIEWPOINT_LOCKED;
    } else {
        this->viewpoint = VIEWPOINT_NONE;
    }

    Interface_SetSceneRestrictions(this);
    Environment_PlaySceneSequence(this);
    gSaveContext.seqId = this->sceneSequences.seqId;
    gSaveContext.natureAmbienceId = this->sceneSequences.natureAmbienceId;
    Actor_InitPlayerHorse(this, GET_PLAYER(this));
    AnimTaskQueue_Update(this, &this->animTaskQueue);
    gSaveContext.respawnFlag = 0;

#if DEBUG_FEATURES
    if (R_USE_DEBUG_CUTSCENE) {
        static u64 sDebugCutsceneScriptBuf[0xA00];

        gDebugCutsceneScript = sDebugCutsceneScriptBuf;
        PRINTF("\nkawauso_data=[%x]", gDebugCutsceneScript);

        // This hardcoded ROM address extends past the end of the ROM file.
        // Presumably the ROM was larger at a previous point in development when this debug feature was used.
        DmaMgr_DmaRomToRam(0x03FEB000, gDebugCutsceneScript, sizeof(sDebugCutsceneScriptBuf));
    }
#endif

    //! TODO: investigate issue with this variable set to a random value
    this->gameplayFrames = 0;
}

HobDebugMode gHobDebugMode = HOB_DEBUG_NONE;
f32 gHobBlockAcceleration = 0.5f;
static s32 sHobBlockAccelIndex = 0;
static const char* sHobBlockAccelNames[] = { "Normal", "1/2", "1/4", "1/8", "1/16" };
HobResetAesthetics gHobResetAesthetics = HOB_RESET_ORB_COATING;

// NEW
HobControllerScheme gHobControllerScheme = HOB_CONTROLLER_VANILLA;
HobAnalogResponse gHobAnalogResponse = HOB_ANALOG_RESPONSE_OOT_NATIVE;
HobLocomotionScheme gHobLocomotionScheme = HOB_LOCOMOTION_STEERING;
s32 gHobLocomotionBody = true;
s32 gHobLocomotionFootsteps = true;
s32 gHobLocomotionHeadBob = 100;
s32 gHobWalkingHeadBob = 50;
s32 gHobLocomotionHeadLook = 100;
s32 gHobLocomotionHeadRoll = 100;
s32 gHobGameplayPerspective = true;
s32 gHobAutoZStrafe = true;
s32 gHobFirstPersonBodyVisible = true;
s32 gHobFirstPersonHeadVisible = false;
s32 gHobGameplayWalkingHeadBob = false;
s32 gHobFirstPersonRequested = false;
s32 gHobFirstPersonActive = false;
s32 gHobFirstPersonViewReady = false;
s16 gHobFirstPersonYaw;
s16 gHobFirstPersonPitch;
s32 gHobThirdPersonAutoCenter = false;
HobToadCamera gHobToadCamera = { false, 0, 0x2000, 600, 75, 100, 100, true, 50, false, false, false };

typedef struct {
    const char* label;
    s32* value;
    s32 step;
    s32 minimum;
    s32 maximum;
} HobToadRow;

static s32 sHobToadRow;
static const HobToadRow sHobToadRows[] = {
    { "Distance", &gHobToadCamera.distance, 100, 200, 4000 },
    { "FOV (degrees)", &gHobToadCamera.fov, 5, 10, 90 },
    { "Horizontal sensitivity (%)", &gHobToadCamera.horizontal, 10, 10, 200 },
    { "Vertical sensitivity (%)", &gHobToadCamera.vertical, 10, 10, 200 },
    { "Camera collision", &gHobToadCamera.collision, 1, 0, 1 },
    { "Fog reduction (%)", &gHobToadCamera.fogReduction, 10, 0, 100 },
};

static void HobToad_Adjust(u16 press) {
    const HobToadRow* row;
    s32 count = ARRAY_COUNT(sHobToadRows);

    if (press & BTN_DUP) {
        sHobToadRow = (sHobToadRow + count - 1) % count;
    } else if (press & BTN_DDOWN) {
        sHobToadRow = (sHobToadRow + 1) % count;
    }
    row = &sHobToadRows[sHobToadRow];
    if (press & (BTN_DLEFT | BTN_DRIGHT)) {
        s32 delta = (press & BTN_DLEFT) ? -row->step : row->step;

        if (row->value == &gHobToadCamera.collision) {
            *row->value = !*row->value;
        } else {
            *row->value = CLAMP(*row->value + delta, row->minimum, row->maximum);
        }
    }
}
s32 gHobInteractionRangeBonus = 60;
// NEW: separate skeletal sample and camera-only blended offsets.
s32 gHobGameplayHeadMode;
s32 gHobGameplayHeadCalibrated;
s32 gHobGameplayHeadSampleMode;
s16 gHobGameplayHeadYaw;
s16 gHobGameplayHeadPitch;
s16 gHobGameplayHeadRoll;
s16 gHobGameplayHeadRelativeYaw;
s16 gHobGameplayLookOffsetYaw;
s16 gHobGameplayLookOffsetPitch;
s16 gHobGameplayLookOffsetRoll;
// NEW: visual only, never part of the player movement reference.
s32 gHobClimbAutoCenter = true;
s32 gHobClimbQuickTurn = true;
s32 gHobClimbHeadBob = 50;
s32 gHobClimbLookActive;
HobClimbDirection gHobClimbDirection = HOB_CLIMB_DIR_NONE;
s32 gHobClimbCenterReady;
s32 gHobClimbSwingTimer = -1;
s16 gHobClimbAnimatedPitch;
s16 gHobClimbVisiblePitch;
s16 gHobClimbLookYaw;
s16 gHobClimbLookPitch;
// END NEW
// END NEW
// END NEW
s32 gHobHeadLookMode;
s32 gHobHeadLookCalibrated;
s16 gHobHeadLookTargetPitch;
s16 gHobHeadLookTargetYaw;
s16 gHobHeadLookPitch;
s16 gHobHeadLookYaw;
s32 gHobFpStrafeActive = false;
// 0: no sample, 1: provisional drawn pose, 2: neutral idle sample.
s32 gHobNeutralEyeValid = 0;
f32 gHobNeutralEyeX;
f32 gHobNeutralEyeY;
f32 gHobNeutralEyeZ;
static s32 sHobLocomotionRow = 0;
// END NEW

static s32 sHobRoomResetSfxPlayed = false;

static s32 sHobDebugSelection = 0;
static s32 sHobMusicIndex = 0;

// NEW
static s32 sHobSelectedChannel = 0;

#define HOB_DEBUG_SONG_COUNT 256

static u8 sHobChannelVolumes[HOB_DEBUG_SONG_COUNT][16];
static u8 sHobChannelMuted[HOB_DEBUG_SONG_COUNT][16];
static s32 sHobSoloChannel[HOB_DEBUG_SONG_COUNT];

static u8 sHobMusicMixInitialized = 0;

static const char* sHobDebugNames[] = {
    "Free Flight",
    "Animation Viewer",
    "Music Viewer",

    // NEW
    "Controller Scheme",
    "First Person Mode Settings",
    "Captain Toad Camera",
    "Block Physics",
    "SFX Viewer",
    // END NEW
};

// NEW
static const char* sHobControllerSchemeNames[] = {
    "Vanilla",
    "Classic Controller (experimental)",
    "Modern Controller (experimental)",
};

HobCameraDiagnostics gHobCameraDiag = { false, 0, -1, -1, -1, -1, -1, -1, -1 };
static s32 sHobGameplayFovX = 50;
static s32 sHobGameplayFovY = 50;
static s32 sHobAimingFovX = 0;
static s32 sHobAimingFovY = 0;

static const struct {
    const char* label;
    s32* value;
    s32 y;
    s32 isToggle;
} sHobLocomotionRows[] = {
    { "Natural Head Bob (position)", &gHobLocomotionHeadBob, 9, false },
    { "Natural Head Look (pitch, yaw)", &gHobLocomotionHeadLook, 10, false },
    { "Natural Head Roll (tilt)", &gHobLocomotionHeadRoll, 11, false },
    { "Walking Head Bob", &gHobWalkingHeadBob, 14, false },
    { "Climbing Head Motion", &gHobClimbHeadBob, 15, false },
    { "Interaction Range Bonus", &gHobInteractionRangeBonus, 16, false },
    { "3P Auto-Center", &gHobThirdPersonAutoCenter, 18, true },
    { "Gameplay FOV X", &sHobGameplayFovX, 20, false },
    { "Gameplay FOV Y", &sHobGameplayFovY, 21, false },
    { "Aiming FOV X", &sHobAimingFovX, 22, false },
    { "Aiming FOV Y", &sHobAimingFovY, 23, false },
    { "Camera Diagnostics", &gHobCameraDiag.enabled, 24, true },
};
// END NEW

static const char* sHobMusicNames[] = {
    "Enemy Battle",
    "Zelda's Lullaby",
    "Zora's Domain",
    "Snowhead Temple",
    "The Indigo-Gos",
};

static const u16 sHobMusicIds[] = {
    NA_BGM_ENEMY,
    NA_BGM_ZELDA_THEME,
    NA_BGM_ZORA_DOMAIN,
    NA_BGM_SNOWHEAD_TEMPLE,
    NA_BGM_INDIGO_GO_CONCERT,
};

#define HOB_DEBUG_MENU_COUNT ARRAY_COUNT(sHobDebugNames)
#define HOB_LOCOMOTION_ROW_COUNT ARRAY_COUNT(sHobLocomotionRows)
#define HOB_DEBUG_MUSIC_COUNT ARRAY_COUNT(sHobMusicIds)

static const char* HobDebug_GetSongName(s32 songIndex) {
    s32 i;

    for (i = 0; i < HOB_DEBUG_MUSIC_COUNT; i++) {
        if (sHobMusicIds[i] == songIndex) {
            return sHobMusicNames[i];
        }
    }

    return "Unknown";
}

static void HobDebug_InitMusicMix(void) {
    s32 i;
    s32 j;

    if (sHobMusicMixInitialized) {
        return;
    }

    for (j = 0; j < HOB_DEBUG_SONG_COUNT; j++) {
        sHobSoloChannel[j] = -1;

        for (i = 0; i < 16; i++) {
            sHobChannelVolumes[j][i] = 127;
            sHobChannelMuted[j][i] = 0;
        }
    }

    sHobMusicMixInitialized = 1;
}

static s32 HobDebug_GetPlayingSong(void) {
    SequencePlayer* bgmPlayer =
        &gAudioCtx.seqPlayers[SEQ_PLAYER_BGM_MAIN];

    if (bgmPlayer->enabled) {
        return bgmPlayer->seqId;
    } else {
        return -1;
    }
}

u8 HobDebug_GetChannelMixVolume(s32 songIndex, s32 channelIndex) {
    if (!sHobMusicMixInitialized ||
        (songIndex < 0) ||
        (songIndex >= HOB_DEBUG_SONG_COUNT) ||
        (channelIndex < 0) ||
        (channelIndex >= 16)) {
        return 127;
    }

    if ((sHobChannelMuted[songIndex][channelIndex] == 1) ||
        ((sHobSoloChannel[songIndex] > -1) &&
         (channelIndex != sHobSoloChannel[songIndex]))) {
        return 0;
    } else {
        return sHobChannelVolumes[songIndex][channelIndex];
    }
}

static void HobDebug_ApplyChannelVolume(s32 channelIndex) {
    s32 songIndex = HobDebug_GetPlayingSong();

    if ((songIndex < 0) ||
        (songIndex >= HOB_DEBUG_SONG_COUNT)) {
        return;
    }

    SEQCMD_SET_CHANNEL_VOLUME(
        SEQ_PLAYER_BGM_MAIN,
        channelIndex,
        0,
        HobDebug_GetChannelMixVolume(songIndex, channelIndex)
    );
}

static void HobDebug_PlayMusic(void) {
    SEQCMD_PLAY_SEQUENCE(
        SEQ_PLAYER_BGM_MAIN,
        0,
        0,
        sHobMusicIds[sHobMusicIndex]
    );
}

// NEW
#define HOB_INPUT_DPAD_MASK (BTN_DUP | BTN_DDOWN | BTN_DLEFT | BTN_DRIGHT)
#define HOB_INPUT_C_MASK (BTN_CUP | BTN_CDOWN | BTN_CLEFT | BTN_CRIGHT)

// Direction buttons reserved by debug stay blocked until release.
static u16 sHobInputBlockedDirections = 0;
static u16 sHobInputSuppressedDirections = 0;

static void HobInput_UpdateDebugReservations(Input* input) {
    u16 reserveMask = 0;

    sHobInputSuppressedDirections = sHobInputBlockedDirections;

    if (gHobDebugMode != HOB_DEBUG_NONE) {
        reserveMask = HOB_INPUT_DPAD_MASK | HOB_INPUT_C_MASK;
    } else if (input->cur.button & BTN_L) {
        // L+D-pad is reserved for debug; L+C is a perspective command.
        reserveMask = HOB_INPUT_DPAD_MASK;
    }

    sHobInputSuppressedDirections |= (input->cur.button | input->prev.button |
                                     input->press.button | input->rel.button) & reserveMask;

    // Suppress the release edge this frame, but allow the next fresh press.
    sHobInputBlockedDirections = sHobInputSuppressedDirections & input->cur.button;
}

s32 HobInput_IsModern(void) {
    return gHobControllerScheme == HOB_CONTROLLER_MODERN;
}

// The inventory editor shares the pause menu's left and debug buttons.
u16 HobInput_PauseLeftButton(void) {
    return HobInput_IsModern() ? BTN_L : BTN_Z;
}

u16 HobInput_PauseDebugButton(void) {
    return HobInput_IsModern() ? BTN_Z : BTN_L;
}

s32 HobInput_UsesDpadItems(void) {
    return (gHobControllerScheme == HOB_CONTROLLER_CLASSIC) ||
           (gHobControllerScheme == HOB_CONTROLLER_MODERN);
}

u16 HobInput_RemapButtons(u16 buttons) {
    if (HobInput_UsesDpadItems()) {
        // Each physical D-pad direction is eight bits above its logical C-button.
        return (buttons & ~(HOB_INPUT_DPAD_MASK | HOB_INPUT_C_MASK)) |
               ((buttons & HOB_INPUT_DPAD_MASK) >> 8);
    }

    return buttons;
}

void HobInput_Remap(Input* input) {
    u16 blockedDpad;

    if (!HobInput_UsesDpadItems()) {
        return;
    }

    blockedDpad = sHobInputSuppressedDirections & HOB_INPUT_DPAD_MASK;
    if (gHobDebugMode != HOB_DEBUG_NONE) {
        blockedDpad |= HOB_INPUT_DPAD_MASK;
    }

    input->cur.button = HobInput_RemapButtons(input->cur.button & ~blockedDpad);
    input->prev.button = HobInput_RemapButtons(input->prev.button & ~blockedDpad);
    input->press.button = HobInput_RemapButtons(input->press.button & ~blockedDpad);
    input->rel.button = HobInput_RemapButtons(input->rel.button & ~blockedDpad);
}
// END NEW

// NEW: use the same debug reservations for individual gameplay consumers.
u16 HobInput_GetGameplayPress(const Input* input) {
    Input mappedInput = *input;

    HobInput_Remap(&mappedInput);
    return mappedInput.press.button;
}

// Physical C inputs are separate from the translated item/Navi channel.
u16 HobInput_GetCameraButtons(u16 buttons) {
    if (!HobInput_UsesDpadItems() || (gHobDebugMode != HOB_DEBUG_NONE)) {
        return 0;
    }

    return buttons & HOB_INPUT_C_MASK & ~sHobInputSuppressedDirections;
}
// END NEW

#include "hob_sfx_viewer.inc.c"

static void HobDebug_Update(PlayState* play) {
    Input* input = &play->state.input[0];
    u16 consumedButtons = 0;
    s32 i;

    s32 songIndex = HobDebug_GetPlayingSong();

    HobDebug_InitMusicMix();

    if (gHobDebugMode == HOB_DEBUG_SFX) {
        HobSfxViewer_Update(input);
        // Exclusive transport; no game/pause/map-select input escapes.
        input->press.button = 0;
        input->cur.button = 0;
        return;
    }

    // Open the menu or exit the active debug mode.
    if ((input->cur.button & BTN_L) &&
        (input->press.button & BTN_DUP)) {

        if (gHobDebugMode == HOB_DEBUG_NONE) {
            gHobDebugMode = HOB_DEBUG_MENU;
        } else {
            gHobDebugMode = HOB_DEBUG_NONE;
        }

        // Don't also turn a pause page when L and D-Up are pressed together.
        if (IS_PAUSED(&play->pauseCtx) && HobInput_IsModern()) {
            input->press.button &= ~BTN_L;
        }
        input->press.button &= ~BTN_DUP;
        input->cur.button &= ~BTN_DUP;
        return;
    }

    switch (gHobDebugMode) {
        case HOB_DEBUG_MENU:
            if (input->press.button & BTN_DUP) {
                sHobDebugSelection =
                    (sHobDebugSelection + HOB_DEBUG_MENU_COUNT - 1)
                    % HOB_DEBUG_MENU_COUNT;
            }

            if (input->press.button & BTN_DDOWN) {
                sHobDebugSelection =
                    (sHobDebugSelection + 1)
                    % HOB_DEBUG_MENU_COUNT;
            }

            if (input->press.button & BTN_A) {
                if ((HOB_DEBUG_FREE_FLIGHT + sHobDebugSelection) == HOB_DEBUG_SFX) {
                    if (HobSfxViewer_Begin(play)) {
                        gHobDebugMode = HOB_DEBUG_SFX;
                        input->press.button = 0;
                        input->cur.button = 0;
                        return;
                    }
                } else {
                    gHobDebugMode = HOB_DEBUG_FREE_FLIGHT + sHobDebugSelection;
                }
            }

            if (input->press.button & BTN_B) {
                gHobDebugMode = HOB_DEBUG_NONE;
            }

            consumedButtons = BTN_DUP | BTN_DDOWN |
                              BTN_DLEFT | BTN_DRIGHT |
                              BTN_A | BTN_B;
            break;

        // NEW
        case HOB_DEBUG_CONTROLLER_SCHEME:
            if (input->press.button & BTN_DLEFT) {
                gHobControllerScheme =
                    (gHobControllerScheme +
                     HOB_CONTROLLER_SCHEME_COUNT - 1)
                    % HOB_CONTROLLER_SCHEME_COUNT;
            }

            if (input->press.button & BTN_DRIGHT) {
                gHobControllerScheme =
                    (gHobControllerScheme + 1)
                    % HOB_CONTROLLER_SCHEME_COUNT;
            }

            if (input->press.button & (BTN_A | BTN_B)) {
                gHobDebugMode = HOB_DEBUG_MENU;
            }

            consumedButtons = BTN_DUP | BTN_DDOWN |
                              BTN_DLEFT | BTN_DRIGHT |
                              BTN_A | BTN_B;
            break;
        case HOB_DEBUG_BLOCK_PHYSICS:
            if (input->press.button & (BTN_DLEFT | BTN_DRIGHT)) {
                s32 count = ARRAY_COUNT(sHobBlockAccelNames);
                s32 step = (input->press.button & BTN_DLEFT) ? -1 : 1;

                sHobBlockAccelIndex = (sHobBlockAccelIndex + count + step) % count;
                gHobBlockAcceleration = 0.5f / (1 << sHobBlockAccelIndex);
            }
            if (input->press.button & (BTN_A | BTN_B)) {
                gHobDebugMode = HOB_DEBUG_MENU;
            }
            consumedButtons = BTN_DUP | BTN_DDOWN | BTN_DLEFT | BTN_DRIGHT | BTN_A | BTN_B;
            break;

        case HOB_DEBUG_TOAD_CAMERA:
            HobToad_Adjust(input->press.button);
            if (input->press.button & (BTN_A | BTN_B)) {
                gHobDebugMode = HOB_DEBUG_MENU;
            }
            consumedButtons = BTN_DUP | BTN_DDOWN | BTN_DLEFT | BTN_DRIGHT | BTN_A | BTN_B;
            break;

        case HOB_DEBUG_LOCOMOTION_LAB:
            if (input->press.button & BTN_DUP) {
                sHobLocomotionRow = (sHobLocomotionRow + HOB_LOCOMOTION_ROW_COUNT - 1) % HOB_LOCOMOTION_ROW_COUNT;
            }
            if (input->press.button & BTN_DDOWN) {
                sHobLocomotionRow = (sHobLocomotionRow + 1) % HOB_LOCOMOTION_ROW_COUNT;
            }
            if (input->press.button & (BTN_DLEFT | BTN_DRIGHT)) {
                s32* value = sHobLocomotionRows[sHobLocomotionRow].value;
                s32 step = (input->press.button & BTN_DLEFT) ? -5 : 5;

                if (value == &gHobInteractionRangeBonus) {
                    *value = CLAMP(*value + step * 2, 0, 120);
                } else if ((value == &sHobAimingFovX) || (value == &sHobAimingFovY)) {
                    *value = CLAMP(*value + step, 0, 200);
                } else if (sHobLocomotionRows[sHobLocomotionRow].isToggle) {
                    *value = !*value;
                } else {
                    *value = CLAMP(*value + step, 0, 100);
                }
            }
            if (input->press.button & (BTN_A | BTN_B)) {
                gHobDebugMode = HOB_DEBUG_MENU;
            }
            consumedButtons = BTN_DUP | BTN_DDOWN | BTN_DLEFT | BTN_DRIGHT | BTN_A | BTN_B;
            break;
        // END NEW

        case HOB_DEBUG_MUSIC:
            if (input->press.button & BTN_DUP) {
                sHobSelectedChannel--;

                if (sHobSelectedChannel == -1) {
                    sHobSelectedChannel = 15;
                }
            }

            if (input->press.button & BTN_DDOWN) {
                sHobSelectedChannel++;

                if (sHobSelectedChannel == 16) {
                    sHobSelectedChannel = 0;
                }
            }

            if ((songIndex >= 0) &&
                (songIndex < HOB_DEBUG_SONG_COUNT)) {

                if (input->press.button & BTN_DLEFT) {
                    if (sHobChannelVolumes[songIndex][sHobSelectedChannel] > 5) {
                        sHobChannelVolumes[songIndex][sHobSelectedChannel] -= 5;
                    } else {
                        sHobChannelVolumes[songIndex][sHobSelectedChannel] = 0;
                    }

                    HobDebug_ApplyChannelVolume(sHobSelectedChannel);
                }

                if (input->press.button & BTN_DRIGHT) {
                    if (sHobChannelVolumes[songIndex][sHobSelectedChannel] < 122) {
                        sHobChannelVolumes[songIndex][sHobSelectedChannel] += 5;
                    } else {
                        sHobChannelVolumes[songIndex][sHobSelectedChannel] = 127;
                    }

                    HobDebug_ApplyChannelVolume(sHobSelectedChannel);
                }

                if (input->press.button & BTN_CDOWN) {
                    sHobChannelMuted[songIndex][sHobSelectedChannel] =
                        !sHobChannelMuted[songIndex][sHobSelectedChannel];

                    HobDebug_ApplyChannelVolume(sHobSelectedChannel);
                }

                if (input->press.button & BTN_CUP) {
                    if (sHobSoloChannel[songIndex] == sHobSelectedChannel) {
                        sHobSoloChannel[songIndex] = -1;
                    } else {
                        sHobSoloChannel[songIndex] = sHobSelectedChannel;
                    }

                    for (i = 0; i < 16; i++) {
                        HobDebug_ApplyChannelVolume(i);
                    }
                }

                if (input->press.button & BTN_R) {
                    sHobSoloChannel[songIndex] = -1;

                    for (i = 0; i < 16; i++) {
                        sHobChannelVolumes[songIndex][i] = 127;
                        sHobChannelMuted[songIndex][i] = 0;
                        HobDebug_ApplyChannelVolume(i);
                    }
                }
            }

            if (input->press.button & BTN_CLEFT) {
                sHobMusicIndex =
                    (sHobMusicIndex + HOB_DEBUG_MUSIC_COUNT - 1)
                    % HOB_DEBUG_MUSIC_COUNT;
            }

            if (input->press.button & BTN_CRIGHT) {
                sHobMusicIndex =
                    (sHobMusicIndex + 1)
                    % HOB_DEBUG_MUSIC_COUNT;
            }

            if (input->press.button & BTN_A) {
                HobDebug_PlayMusic();
            }

            if (input->press.button & BTN_B) {
                SEQCMD_STOP_SEQUENCE(SEQ_PLAYER_BGM_MAIN, 0);
            }

            consumedButtons = BTN_DUP | BTN_DDOWN |
                              BTN_DLEFT | BTN_DRIGHT |
                              BTN_CLEFT | BTN_CRIGHT |
                              BTN_CDOWN | BTN_CUP |
                              BTN_A | BTN_B | BTN_R;
            break;

        default:
            break;
    }

    // Prevent menu inputs from also controlling gameplay.
    input->press.button &= ~consumedButtons;
    input->cur.button &= ~consumedButtons;
}

// Raw binary angles preserve small residual rolls. -1 means no sample.
static void HobDebug_DrawCamera(PlayState* play, GfxPrint* printer) {
    Camera* cam = GET_ACTIVE_CAM(play);
    Player* player = GET_PLAYER(play);
    HobCameraDiagnostics* d = &gHobCameraDiag;
    Vec3f* head;
    Vec3f* eye = &play->view.eye;
    s32 distance;
    s32 i;
    s32 values[20];
    static const char* labels[] = {
        "Cam", "Setting", "Mode", "Func", "BG cam", "Anim in", "Anim out", "Timer",
        "Pitch", "Yaw", "Roll", "HeadRoll", "Offset", "Parallel", "Swim", "Climb",
        "1P", "Ready", "Hidden", "Aiming"
    };
    static s32 previous[ARRAY_COUNT(labels)];
    static s32 highlight[ARRAY_COUNT(labels)];
    static PlayState* lastPlay;
    static u32 lastFrame;

    if ((cam == NULL) || (player == NULL)) {
        return;
    }
    head = &player->bodyPartsPos[PLAYER_BODYPART_HEAD];
    distance = (s32)(10.0f * sqrtf(SQ(eye->x - head->x) + SQ(eye->y - head->y) + SQ(eye->z - head->z)));
    values[0] = play->activeCamId;
    values[1] = cam->setting;
    values[2] = cam->mode;
    values[3] = d->function;
    values[4] = cam->bgCamIndex;
    values[5] = d->firstState;
    values[6] = cam->animState;
    values[7] = d->peakTimer;
    values[8] = cam->camDir.x;
    values[9] = cam->camDir.y;
    values[10] = cam->roll;
    values[11] = gHobGameplayHeadRoll;
    values[12] = gHobGameplayLookOffsetRoll;
    values[13] = d->parallel;
    values[14] = !!(player->stateFlags1 & PLAYER_STATE1_27);
    values[15] = d->climbing;
    values[16] = gHobFirstPersonActive;
    values[17] = gHobFirstPersonViewReady;
    values[18] = d->hidden;
    values[19] = d->aiming;

    GfxPrint_SetColor(printer, 100, 220, 255, 255);
    GfxPrint_SetPos(printer, 1, 5);
    GfxPrint_Printf(printer, "F%d C%d", (s32)play->gameplayFrames, d->calls);
    for (i = 0; i < ARRAY_COUNT(labels); i++) {
        if ((lastPlay != play) || (lastFrame + 1 != play->gameplayFrames)) {
            highlight[i] = 0;
        } else if (values[i] != previous[i]) {
            highlight[i] = 3;
        }
        previous[i] = values[i];
        if (highlight[i] > 0) {
            highlight[i]--;
            GfxPrint_SetColor(printer, 255, 220, 80, 255);
        } else if ((i >= 13) && (values[i] == 1)) {
            GfxPrint_SetColor(printer, 100, 255, 120, 255);
        } else {
            GfxPrint_SetColor(printer, 255, 255, 255, 255);
        }
        GfxPrint_SetPos(printer, 1, 6 + i);
        GfxPrint_Printf(printer, "%s %d", labels[i], values[i]);
    }
    // Place pose diagnostics alongside the roll readings, clear of the HUD.
    GfxPrint_SetColor(printer, 100, 220, 255, 255);
    GfxPrint_SetPos(printer, 25, 16);
    GfxPrint_Printf(printer, "HeadMode %d", gHobGameplayHeadMode);
    GfxPrint_SetPos(printer, 25, 17);
    GfxPrint_Printf(printer, "SampleMode %d", gHobGameplayHeadSampleMode);
    GfxPrint_SetPos(printer, 25, 18);
    GfxPrint_Printf(printer, "Calibrated %d", gHobGameplayHeadCalibrated);
    lastPlay = play;
    lastFrame = play->gameplayFrames;
    GfxPrint_SetColor(printer, 100, 220, 255, 255);
    GfxPrint_SetPos(printer, 1, 26);
    GfxPrint_Printf(printer, "Act %08X", (u32)player->actionFunc);
    // Heuristic only. Boomerang pullback can legitimately exceed 15 units.
    if (gHobFirstPersonActive && gHobFirstPersonViewReady && (distance > 150)) {
        GfxPrint_SetColor(printer, 255, 90, 90, 255);
    }
    GfxPrint_SetPos(printer, 1, 27);
    GfxPrint_Printf(printer, "EyeHead %d.%d", distance / 10, distance % 10);
}

void HobDebug_Draw(GfxPrint* printer) {
    s32 i;
    SequencePlayer* bgmPlayer = &gAudioCtx.seqPlayers[SEQ_PLAYER_BGM_MAIN];
    SequenceChannel* channel;

    s32 songIndex = HobDebug_GetPlayingSong();

    if (gHobDebugMode == HOB_DEBUG_NONE) {
        return;
    }

    GfxPrint_SetPos(printer, 3, 6);
    GfxPrint_SetColor(printer, 100, 220, 255, 255);
    GfxPrint_Printf(printer, "HOB DEBUG");

    switch (gHobDebugMode) {
        case HOB_DEBUG_MENU:
            for (i = 0; i < HOB_DEBUG_MENU_COUNT; i++) {
                GfxPrint_SetPos(printer, 3, 8 + i);

                if (i == sHobDebugSelection) {
                    GfxPrint_SetColor(printer, 255, 220, 80, 255);
                } else {
                    GfxPrint_SetColor(printer, 255, 255, 255, 255);
                }

                GfxPrint_Printf(
                    printer,
                    "%s %s",
                    i == sHobDebugSelection ? ">" : " ",
                    sHobDebugNames[i]
                );
            }
            if (sHobSfxEntryBlocked &&
                (HOB_DEBUG_FREE_FLIGHT + sHobDebugSelection == HOB_DEBUG_SFX)) {
                GfxPrint_SetPos(printer, 3, 18);
                GfxPrint_SetColor(printer, 255, 180, 90, 255);
                GfxPrint_Printf(printer, "Wait for settled gameplay");
            }
            break;

        case HOB_DEBUG_SFX:
            HobSfxViewer_Draw(printer);
            break;

        case HOB_DEBUG_FREE_FLIGHT:
            GfxPrint_SetPos(printer, 3, 8);
            GfxPrint_Printf(printer, "Free Flight");
            break;

        case HOB_DEBUG_ANIMATION:
            GfxPrint_SetPos(printer, 3, 8);
            GfxPrint_Printf(printer, "Animation Viewer");
            break;

        // NEW
        case HOB_DEBUG_CONTROLLER_SCHEME:
            GfxPrint_SetPos(printer, 3, 8);
            GfxPrint_SetColor(printer, 100, 220, 255, 255);
            GfxPrint_Printf(printer, "Controller Scheme");

            GfxPrint_SetPos(printer, 3, 10);
            GfxPrint_SetColor(printer, 255, 220, 80, 255);
            GfxPrint_Printf(
                printer,
                "< %s >",
                sHobControllerSchemeNames[gHobControllerScheme]
            );
            break;
        case HOB_DEBUG_BLOCK_PHYSICS:
            GfxPrint_SetPos(printer, 3, 8);
            GfxPrint_Printf(printer, "Block Physics");
            GfxPrint_SetPos(printer, 3, 10);
            GfxPrint_Printf(printer, "Acceleration  < %s >", sHobBlockAccelNames[sHobBlockAccelIndex]);
            GfxPrint_SetPos(printer, 3, 12);
            GfxPrint_Printf(printer, "D-Pad L/R: Change   B: Back");
            break;

        case HOB_DEBUG_TOAD_CAMERA:
            GfxPrint_SetPos(printer, 3, 8);
            GfxPrint_Printf(printer, "Captain Toad Camera");
            for (i = 0; i < (s32)ARRAY_COUNT(sHobToadRows); i++) {
                const HobToadRow* row = &sHobToadRows[i];

                GfxPrint_SetColor(printer, 255, i == sHobToadRow ? 220 : 255, i == sHobToadRow ? 80 : 255, 255);
                GfxPrint_SetPos(printer, 2, 10 + i * 2);
                GfxPrint_Printf(printer, "%s %s", i == sHobToadRow ? ">" : " ", row->label);
                GfxPrint_SetPos(printer, 33, 10 + i * 2);
                if (row->value == &gHobToadCamera.collision) {
                    GfxPrint_Printf(printer, "%s", *row->value ? "ON" : "OFF");
                } else {
                    GfxPrint_Printf(printer, "%d", *row->value);
                }
            }
            GfxPrint_SetPos(printer, 3, 22);
            GfxPrint_Printf(printer, "Modern R3: 3P / 1P / Toad");
            GfxPrint_SetPos(printer, 3, 24);
            GfxPrint_Printf(printer, "D-Pad: adjust   A/B: back");
            break;

        case HOB_DEBUG_LOCOMOTION_LAB:
            GfxPrint_SetColor(printer, 100, 220, 255, 255);
            GfxPrint_SetPos(printer, 2, 4);
            GfxPrint_Printf(printer, "First Person Mode Settings");
            GfxPrint_SetPos(printer, 2, 8);
            GfxPrint_Printf(printer, "Natural Head Movement (Camera)");
            GfxPrint_SetPos(printer, 2, 13);
            GfxPrint_Printf(printer, "Specific Case Tuning");
            GfxPrint_SetPos(printer, 2, 17);
            GfxPrint_Printf(printer, "Third Person");
            GfxPrint_SetPos(printer, 2, 19);
            GfxPrint_Printf(printer, "Field of View");
            GfxPrint_SetPos(printer, 2, 25);
            GfxPrint_Printf(printer, "Gameplay v3.3.20");

            for (i = 0; i < HOB_LOCOMOTION_ROW_COUNT; i++) {
                s32 value = *sHobLocomotionRows[i].value;

                if (i == sHobLocomotionRow) {
                    GfxPrint_SetColor(printer, 255, 220, 80, 255);
                } else {
                    GfxPrint_SetColor(printer, 255, 255, 255, 255);
                }
                GfxPrint_SetPos(printer, 2, sHobLocomotionRows[i].y);
                GfxPrint_Printf(printer, "%s %s", i == sHobLocomotionRow ? ">" : " ", sHobLocomotionRows[i].label);
                GfxPrint_SetPos(printer, 35, sHobLocomotionRows[i].y);
                if (sHobLocomotionRows[i].value == &gHobInteractionRangeBonus) {
                    GfxPrint_Printf(printer, "+%d", value);
                } else if (sHobLocomotionRows[i].isToggle) {
                    GfxPrint_Printf(printer, "%s", value ? "ON" : "OFF");
                } else {
                    GfxPrint_Printf(printer, "%d%%", value);
                }
            }
            break;
        // END NEW

        case HOB_DEBUG_MUSIC:
            GfxPrint_SetPos(printer, 3, 8);
            GfxPrint_Printf(printer, "Music Viewer");

            GfxPrint_SetPos(printer, 3, 10);
            GfxPrint_SetColor(printer, 255, 255, 255, 255);
            GfxPrint_Printf(
                printer,
                "Selected: %02X %s",
                sHobMusicIds[sHobMusicIndex],
                sHobMusicNames[sHobMusicIndex]
            );

            GfxPrint_SetPos(printer, 3, 11);
            GfxPrint_SetColor(printer, 100, 220, 255, 255);

            if ((songIndex < 0) ||
                (songIndex >= HOB_DEBUG_SONG_COUNT)) {
                GfxPrint_Printf(printer, "Playing: None");
                break;
            }

            GfxPrint_Printf(
                printer,
                "Playing:  %02X %s",
                songIndex,
                HobDebug_GetSongName(songIndex)
            );

            for (i = 0; i < 16; i++) {
                channel = bgmPlayer->channels[i];

                if (sHobSelectedChannel == i) {
                    GfxPrint_SetColor(printer, 255, 220, 80, 255);
                } else if ((channel != NULL) &&
                           IS_SEQUENCE_CHANNEL_VALID(channel) &&
                           channel->enabled) {
                    GfxPrint_SetColor(printer, 255, 255, 255, 255);
                } else {
                    GfxPrint_SetColor(printer, 128, 128, 128, 255);
                }

                GfxPrint_SetPos(printer, 3, 12 + i);
                GfxPrint_Printf(printer, "Channel %02d  Vol: %3d",
                                i, sHobChannelVolumes[songIndex][i]);

                if (sHobChannelMuted[songIndex][i]) {
                    GfxPrint_Printf(printer, " MUTE");
                }

                if (sHobSoloChannel[songIndex] == i) {
                    GfxPrint_Printf(printer, " SOLO");
                }
            }
            // END NEW
            
            break;

        default:
            break;
    }
}

// Individual accepted block requests share one Room Reset sound per update.
// Shared Farore orb rendering; each restoring actor controls its own animation.
void HobReset_DrawOrb(PlayState* play, Vec3f* pos, f32 scale, s32 alpha) {
    OPEN_DISPS(play->state.gfxCtx, __FILE__, __LINE__);

    POLY_XLU_DISP = Gfx_SetupDL(POLY_XLU_DISP, SETUPDL_25);

    Matrix_Push();
    Matrix_Translate(pos->x, pos->y, pos->z, MTXMODE_NEW);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Mult(&play->billboardMtxF, MTXMODE_APPLY);
    Matrix_Push();

    gDPPipeSync(POLY_XLU_DISP++);
    gDPSetPrimColor(POLY_XLU_DISP++, 128, 128, 255, 255, 200, alpha);
    gDPSetEnvColor(POLY_XLU_DISP++, 100, 200, 0, 255);

    Matrix_RotateZ(BINANG_TO_RAD_ALT2((play->gameplayFrames * 1500) & 0xFFFF), MTXMODE_APPLY);
    MATRIX_FINALIZE_AND_LOAD(POLY_XLU_DISP++, play->state.gfxCtx, __FILE__, __LINE__);
    gSPDisplayList(POLY_XLU_DISP++, gEffFlash1DL);

    Matrix_Pop();
    Matrix_RotateZ(BINANG_TO_RAD_ALT2(~((play->gameplayFrames * 1200) & 0xFFFF)), MTXMODE_APPLY);
    MATRIX_FINALIZE_AND_LOAD(POLY_XLU_DISP++, play->state.gfxCtx, __FILE__, __LINE__);
    gSPDisplayList(POLY_XLU_DISP++, gEffFlash1DL);

    Matrix_Pop();

    CLOSE_DISPS(play->state.gfxCtx, __FILE__, __LINE__);
}

// Draw-only fade: never update a scene transition or the shared flash register.
void HobLinkWarp_SetFade(s32 alpha) {
    TransitionFade_SetColor(&sHobLinkWarpFade, RGBA8(160, 160, 160, CLAMP(alpha, 0, 255)));
}

void HobRoomReset_Request(PlayState* play) {
    sHobRoomResetPendingRoom = play->roomCtx.curRoom.num;
}

s32 HobRoomReset_IsRequested(PlayState* play) {
    return (sHobRoomResetActiveRoom >= 0) && (sHobRoomResetActiveRoom == play->roomCtx.curRoom.num);
}

void HobRoomReset_NotifyAccepted(void) {
    if ((gHobResetAesthetics == HOB_RESET_ORIGINAL) || sHobRoomResetSfxPlayed) {
        return;
    }

    SFX_PLAY_CENTERED(NA_SE_PL_MAGIC_WIND_WARP);
    sHobRoomResetSfxPlayed = true;
}

void Play_Update(PlayState* this) {
    Input* input = this->state.input;
    s32 isPaused = IS_PAUSED(&this->pauseCtx);
    s32 pad1;

    sHobRoomResetSfxPlayed = false;
    // NEW: capture reservations before debug consumes the physical input.
    HobInput_UpdateDebugReservations(&input[0]);
    // END NEW
    gHobToadCamera.panning = false;
    HobDebug_Update(this);

#if DEBUG_FEATURES
    if ((SREG(1) < 0) || (DREG(0) != 0)) {
        SREG(1) = 0;
#if PLATFORM_GC
        ZeldaArena_Display();
#endif
    }

    if ((R_HREG_MODE == HREG_MODE_PRINT_OBJECT_TABLE) && (R_PRINT_OBJECT_TABLE_TRIGGER < 0)) {
        u32 i;
        s32 pad2;

        R_PRINT_OBJECT_TABLE_TRIGGER = 0;
        PRINTF("object_exchange_rom_address %u\n", gObjectTableSize);
        PRINTF("RomStart RomEnd   Size\n");

        for (i = 0; i < gObjectTableSize; i++) {
            s32 size = gObjectTable[i].vromEnd - gObjectTable[i].vromStart;

            PRINTF("%08x-%08x %08x(%8.3fKB)\n", gObjectTable[i].vromStart, gObjectTable[i].vromEnd, size,
                   size / 1024.0f);
        }

        PRINTF("\n");
    }

    // HREG(81) was very likely intended to be HREG(80), which would make more sense given how the
    // HREG debugging system works. If this condition used HREG(80) instead, `HREG_MODE_PRINT_OBJECT_TABLE`
    // would also include the actor overlay table and HREG(82) would be used to trigger it instead.
    if ((HREG(81) == 18) && (HREG(82) < 0)) {
        HREG(82) = 0;
        ActorOverlayTable_LogPrint();
    }
#endif

    gSegments[4] = OS_K0_TO_PHYSICAL(this->objectCtx.slots[this->objectCtx.mainKeepSlot].segment);
    gSegments[5] = OS_K0_TO_PHYSICAL(this->objectCtx.slots[this->objectCtx.subKeepSlot].segment);
    gSegments[2] = OS_K0_TO_PHYSICAL(this->sceneSegment);

    if (HobAudioDebug_GetState() != HOB_AUDIO_IDLE) {
        Rumble_SetUpdateEnabled(false);
        return;
    }

#if ARE_FRAMERATE_OPTIONS_ENABLED
#define FRAMEADVANCE_CAN_UPDATE FrameAdvance_Update(&this->frameAdvCtx, &input[FA_CONTROLLER_PORT])
#else
#define FRAMEADVANCE_CAN_UPDATE true
#endif

    if (FRAMEADVANCE_CAN_UPDATE) {
        if ((this->transitionMode == TRANS_MODE_OFF) && (this->transitionTrigger != TRANS_TRIGGER_OFF)) {
            this->transitionMode = TRANS_MODE_SETUP;
        }

        if (gTransitionTileState != TRANS_TILE_OFF) {
            switch (gTransitionTileState) {
                case TRANS_TILE_PROCESS:
                    if (TransitionTile_Init(&gTransitionTile, 10, 7) == NULL) {
                        PRINTF(T("fbdemo_init呼出し失敗！\n", "fbdemo_init call failed!\n"));
                        gTransitionTileState = TRANS_TILE_OFF;
                    } else {
                        gTransitionTile.zBuffer = (u16*)gZBuffer;
                        gTransitionTileState = TRANS_TILE_READY;
                        R_UPDATE_RATE = 1;
                    }
                    break;

                case TRANS_TILE_READY:
                    TransitionTile_Update(&gTransitionTile);
                    break;

                default:
                    break;
            }
        }

        if ((u32)this->transitionMode != TRANS_MODE_OFF) {
            switch (this->transitionMode) {
                case TRANS_MODE_SETUP:
                    if (this->transitionTrigger != TRANS_TRIGGER_END) {
                        s16 sceneLayer = SCENE_LAYER_CHILD_DAY;

                        Interface_ChangeHudVisibilityMode(HUD_VISIBILITY_NOTHING);

                        if (gSaveContext.save.cutsceneIndex >= CS_INDEX_0) {
                            sceneLayer = SCENE_LAYER_CUTSCENE_FIRST + (gSaveContext.save.cutsceneIndex & 0xF);
                        }

                        // fade out bgm if "continue bgm" flag is not set
                        if (!(gEntranceTable[this->nextEntranceIndex + sceneLayer].field &
                              ENTRANCE_INFO_CONTINUE_BGM_FLAG)) {
                            PRINTF(T("\n\n\nサウンドイニシャル来ました。111", "\n\n\nSound initialized. 111"));
                            if ((this->transitionType < TRANS_TYPE_MAX) && !Environment_IsForcedSequenceDisabled()) {
                                PRINTF(T("\n\n\nサウンドイニシャル来ました。222", "\n\n\nSound initialized. 222"));
                                func_800F6964(0x14);
                                gSaveContext.seqId = (u8)NA_BGM_DISABLED;
                                gSaveContext.natureAmbienceId = NATURE_ID_DISABLED;
                            }
                        }
                    }

#if DEBUG_FEATURES
                    if (!R_TRANS_DBG_ENABLED) {
                        Play_SetupTransition(this, this->transitionType);
                    } else {
                        Play_SetupTransition(this, R_TRANS_DBG_TYPE);
                    }
#else
                    Play_SetupTransition(this, this->transitionType);
#endif

                    if (this->transitionMode >= TRANS_MODE_FILL_WHITE_INIT) {
                        // non-instance modes break out of this switch
                        break;
                    }
                    FALLTHROUGH;
                case TRANS_MODE_INSTANCE_INIT:
                    this->transitionCtx.init(&this->transitionCtx.instanceData);

                    // circle types
                    if ((this->transitionCtx.transitionType >> 5) == 1) {
                        this->transitionCtx.setType(&this->transitionCtx.instanceData,
                                                    this->transitionCtx.transitionType | TC_SET_PARAMS);
                    }

                    gSaveContext.transWipeSpeed = 14;

                    if ((this->transitionCtx.transitionType == TRANS_TYPE_WIPE_FAST) ||
                        (this->transitionCtx.transitionType == TRANS_TYPE_FILL_WHITE2)) {
                        //! @bug TRANS_TYPE_FILL_WHITE2 will never reach this code.
                        //! It is a non-instance type transition which doesn't run this case.
                        gSaveContext.transWipeSpeed = 28;
                    }

                    gSaveContext.transFadeDuration = 60;

                    if ((this->transitionCtx.transitionType == TRANS_TYPE_FADE_BLACK_FAST) ||
                        (this->transitionCtx.transitionType == TRANS_TYPE_FADE_WHITE_FAST)) {
                        gSaveContext.transFadeDuration = 20;
                    } else if ((this->transitionCtx.transitionType == TRANS_TYPE_FADE_BLACK_SLOW) ||
                               (this->transitionCtx.transitionType == TRANS_TYPE_FADE_WHITE_SLOW)) {
                        gSaveContext.transFadeDuration = 150;
                    } else if (this->transitionCtx.transitionType == TRANS_TYPE_FADE_WHITE_INSTANT) {
                        gSaveContext.transFadeDuration = 2;
                    }

                    if ((this->transitionCtx.transitionType == TRANS_TYPE_FADE_WHITE) ||
                        (this->transitionCtx.transitionType == TRANS_TYPE_FADE_WHITE_FAST) ||
                        (this->transitionCtx.transitionType == TRANS_TYPE_FADE_WHITE_SLOW) ||
                        (this->transitionCtx.transitionType == TRANS_TYPE_FADE_WHITE_CS_DELAYED) ||
                        (this->transitionCtx.transitionType == TRANS_TYPE_FADE_WHITE_INSTANT)) {
                        this->transitionCtx.setColor(&this->transitionCtx.instanceData, RGBA8(160, 160, 160, 255));

                        if (this->transitionCtx.setUnkColor != NULL) {
                            this->transitionCtx.setUnkColor(&this->transitionCtx.instanceData,
                                                            RGBA8(160, 160, 160, 255));
                        }
                    } else if (this->transitionCtx.transitionType == TRANS_TYPE_FADE_GREEN) {
                        this->transitionCtx.setColor(&this->transitionCtx.instanceData, RGBA8(140, 140, 100, 255));

                        if (this->transitionCtx.setUnkColor != NULL) {
                            this->transitionCtx.setUnkColor(&this->transitionCtx.instanceData,
                                                            RGBA8(140, 140, 100, 255));
                        }
                    } else if (this->transitionCtx.transitionType == TRANS_TYPE_FADE_BLUE) {
                        this->transitionCtx.setColor(&this->transitionCtx.instanceData, RGBA8(70, 100, 110, 255));

                        if (this->transitionCtx.setUnkColor != NULL) {
                            this->transitionCtx.setUnkColor(&this->transitionCtx.instanceData,
                                                            RGBA8(70, 100, 110, 255));
                        }
                    } else {
                        this->transitionCtx.setColor(&this->transitionCtx.instanceData, RGBA8(0, 0, 0, 0));

                        if (this->transitionCtx.setUnkColor != NULL) {
                            this->transitionCtx.setUnkColor(&this->transitionCtx.instanceData, RGBA8(0, 0, 0, 0));
                        }
                    }

                    if (this->transitionTrigger == TRANS_TRIGGER_END) {
                        this->transitionCtx.setType(&this->transitionCtx.instanceData, TRANS_INSTANCE_TYPE_FILL_OUT);
                    } else {
                        this->transitionCtx.setType(&this->transitionCtx.instanceData, TRANS_INSTANCE_TYPE_FILL_IN);
                    }

                    this->transitionCtx.start(&this->transitionCtx.instanceData);

                    if (this->transitionCtx.transitionType == TRANS_TYPE_FADE_WHITE_CS_DELAYED) {
                        this->transitionMode = TRANS_MODE_INSTANCE_WAIT;
                    } else {
                        this->transitionMode = TRANS_MODE_INSTANCE_RUNNING;
                    }
                    break;

                case TRANS_MODE_INSTANCE_RUNNING:
                    if (this->transitionCtx.isDone(&this->transitionCtx.instanceData)) {
                        if (this->transitionCtx.transitionType >= TRANS_TYPE_MAX) {
                            if (this->transitionTrigger == TRANS_TRIGGER_END) {
                                this->transitionCtx.destroy(&this->transitionCtx.instanceData);
                                func_800BC88C(this);
                                this->transitionMode = TRANS_MODE_OFF;
                            }
                        } else if (this->transitionTrigger != TRANS_TRIGGER_END) {
                            this->state.running = false;

                            if (gSaveContext.gameMode != GAMEMODE_FILE_SELECT) {
                                SET_NEXT_GAMESTATE(&this->state, Play_Init, PlayState);
                                gSaveContext.save.entranceIndex = this->nextEntranceIndex;

                                if (gSaveContext.minigameState == 1) {
                                    gSaveContext.minigameState = 3;
                                }
                            } else {
                                SET_NEXT_GAMESTATE(&this->state, FileSelect_Init, FileSelectState);
                            }
                        } else {
                            this->transitionCtx.destroy(&this->transitionCtx.instanceData);
                            func_800BC88C(this);
                            this->transitionMode = TRANS_MODE_OFF;

                            if (gTransitionTileState == TRANS_TILE_READY) {
                                TransitionTile_Destroy(&gTransitionTile);
                                gTransitionTileState = TRANS_TILE_OFF;
                                R_UPDATE_RATE = 3;
                            }
                        }

                        this->transitionTrigger = TRANS_TRIGGER_OFF;
                    } else {
                        this->transitionCtx.update(&this->transitionCtx.instanceData, R_UPDATE_RATE);
                    }
                    break;
            }

            // update non-instance transitions
            switch (this->transitionMode) {
                case TRANS_MODE_FILL_WHITE_INIT:
                    sTransitionFillTimer = 0;
                    this->envCtx.fillScreen = true;
                    this->envCtx.screenFillColor[0] = 160;
                    this->envCtx.screenFillColor[1] = 160;
                    this->envCtx.screenFillColor[2] = 160;

                    if (this->transitionTrigger != TRANS_TRIGGER_END) {
                        this->envCtx.screenFillColor[3] = 0;
                        this->transitionMode = TRANS_MODE_FILL_IN;
                    } else {
                        this->envCtx.screenFillColor[3] = 255;
                        this->transitionMode = TRANS_MODE_FILL_OUT;
                    }
                    break;

                case TRANS_MODE_FILL_IN:
                    this->envCtx.screenFillColor[3] = (sTransitionFillTimer / 20.0f) * 255.0f;

                    if (sTransitionFillTimer >= 20) {
                        this->state.running = false;
                        SET_NEXT_GAMESTATE(&this->state, Play_Init, PlayState);
                        gSaveContext.save.entranceIndex = this->nextEntranceIndex;
                        this->transitionTrigger = TRANS_TRIGGER_OFF;
                        this->transitionMode = TRANS_MODE_OFF;
                    } else {
                        sTransitionFillTimer++;
                    }
                    break;

                case TRANS_MODE_FILL_OUT:
                    this->envCtx.screenFillColor[3] = (1 - sTransitionFillTimer / 20.0f) * 255.0f;

                    if (sTransitionFillTimer >= 20) {
                        gTransitionTileState = TRANS_TILE_OFF;
                        R_UPDATE_RATE = 3;
                        this->transitionTrigger = TRANS_TRIGGER_OFF;
                        this->transitionMode = TRANS_MODE_OFF;
                        this->envCtx.fillScreen = false;
                    } else {
                        sTransitionFillTimer++;
                    }
                    break;

                case TRANS_MODE_FILL_BROWN_INIT:
                    sTransitionFillTimer = 0;
                    this->envCtx.fillScreen = true;
                    this->envCtx.screenFillColor[0] = 170;
                    this->envCtx.screenFillColor[1] = 160;
                    this->envCtx.screenFillColor[2] = 150;

                    if (this->transitionTrigger != TRANS_TRIGGER_END) {
                        this->envCtx.screenFillColor[3] = 0;
                        this->transitionMode = TRANS_MODE_FILL_IN;
                    } else {
                        this->envCtx.screenFillColor[3] = 255;
                        this->transitionMode = TRANS_MODE_FILL_OUT;
                    }
                    break;

                case TRANS_MODE_INSTANT:
                    if (this->transitionTrigger != TRANS_TRIGGER_END) {
                        this->state.running = false;
                        SET_NEXT_GAMESTATE(&this->state, Play_Init, PlayState);
                        gSaveContext.save.entranceIndex = this->nextEntranceIndex;
                        this->transitionTrigger = TRANS_TRIGGER_OFF;
                        this->transitionMode = TRANS_MODE_OFF;
                    } else {
                        gTransitionTileState = TRANS_TILE_OFF;
                        R_UPDATE_RATE = 3;
                        this->transitionTrigger = TRANS_TRIGGER_OFF;
                        this->transitionMode = TRANS_MODE_OFF;
                    }
                    break;

                case TRANS_MODE_INSTANCE_WAIT:
                    if (gSaveContext.cutsceneTransitionControl != 0) {
                        this->transitionMode = TRANS_MODE_INSTANCE_RUNNING;
                    }
                    break;

                case TRANS_MODE_SANDSTORM_INIT:
                    if (this->transitionTrigger != TRANS_TRIGGER_END) {
                        this->envCtx.sandstormState = SANDSTORM_FILL;
                        this->transitionMode = TRANS_MODE_SANDSTORM;
                    } else {
                        this->envCtx.sandstormState = SANDSTORM_UNFILL;
                        this->envCtx.sandstormPrimA = 255;
                        this->envCtx.sandstormEnvA = 255;
                        this->transitionMode = TRANS_MODE_SANDSTORM;
                    }
                    break;

                case TRANS_MODE_SANDSTORM:
                    SFX_PLAY_CENTERED(NA_SE_EV_SAND_STORM - SFX_FLAG);

                    if (this->transitionTrigger == TRANS_TRIGGER_END) {
                        if (this->envCtx.sandstormPrimA < 110) {
                            gTransitionTileState = TRANS_TILE_OFF;
                            R_UPDATE_RATE = 3;
                            this->transitionTrigger = TRANS_TRIGGER_OFF;
                            this->transitionMode = TRANS_MODE_OFF;
                        }
                    } else {
                        if (this->envCtx.sandstormEnvA == 255) {
                            this->state.running = false;
                            SET_NEXT_GAMESTATE(&this->state, Play_Init, PlayState);
                            gSaveContext.save.entranceIndex = this->nextEntranceIndex;
                            this->transitionTrigger = TRANS_TRIGGER_OFF;
                            this->transitionMode = TRANS_MODE_OFF;
                        }
                    }
                    break;

                case TRANS_MODE_SANDSTORM_END_INIT:
                    if (this->transitionTrigger == TRANS_TRIGGER_END) {
                        this->envCtx.sandstormState = SANDSTORM_DISSIPATE;
                        this->envCtx.sandstormPrimA = 255;
                        this->envCtx.sandstormEnvA = 255;
                        LOG_STRING_T("来た!!!!!!!!!!!!!!!!!!!!!", "It's here!!!!!!!!!!!!!!!!!!!!!", "../z_play.c",
                                     3471);
                        this->transitionMode = TRANS_MODE_SANDSTORM_END;
                    } else {
                        this->transitionMode = TRANS_MODE_SANDSTORM_INIT;
                    }
                    break;

                case TRANS_MODE_SANDSTORM_END:
                    SFX_PLAY_CENTERED(NA_SE_EV_SAND_STORM - SFX_FLAG);

                    if (this->transitionTrigger == TRANS_TRIGGER_END) {
                        if (this->envCtx.sandstormPrimA <= 0) {
                            gTransitionTileState = TRANS_TILE_OFF;
                            R_UPDATE_RATE = 3;
                            this->transitionTrigger = TRANS_TRIGGER_OFF;
                            this->transitionMode = TRANS_MODE_OFF;
                        }
                    }
                    break;

                case TRANS_MODE_CS_BLACK_FILL_INIT:
                    sTransitionFillTimer = 0;
                    this->envCtx.fillScreen = true;
                    this->envCtx.screenFillColor[0] = 0;
                    this->envCtx.screenFillColor[1] = 0;
                    this->envCtx.screenFillColor[2] = 0;
                    this->envCtx.screenFillColor[3] = 255;
                    this->transitionMode = TRANS_MODE_CS_BLACK_FILL;
                    break;

                case TRANS_MODE_CS_BLACK_FILL:
                    if (gSaveContext.cutsceneTransitionControl != 0) {
                        this->envCtx.screenFillColor[3] = gSaveContext.cutsceneTransitionControl;

                        if (gSaveContext.cutsceneTransitionControl <= 100) {
                            gTransitionTileState = TRANS_TILE_OFF;
                            R_UPDATE_RATE = 3;
                            this->transitionTrigger = TRANS_TRIGGER_OFF;
                            this->transitionMode = TRANS_MODE_OFF;
                        }
                    }
                    break;
            }
        }

        PLAY_LOG(3533);

        if (1 && (gTransitionTileState != TRANS_TILE_READY)) {
            PLAY_LOG(3542);

            if ((gSaveContext.gameMode == GAMEMODE_NORMAL) && (this->msgCtx.msgMode == MSGMODE_NONE) &&
                (this->gameOverCtx.state == GAMEOVER_INACTIVE)) {
                KaleidoSetup_Update(this);
            }

            PLAY_LOG(3551);
            isPaused = IS_PAUSED(&this->pauseCtx);

            PLAY_LOG(3555);
            AnimTaskQueue_Reset(&this->animTaskQueue);

            if (!DEBUG_FEATURES) {}

            PLAY_LOG(3561);
            Object_UpdateEntries(&this->objectCtx);

            PLAY_LOG(3577);

            if (!isPaused && (IREG(72) == 0)) {
                PLAY_LOG(3580);

                this->gameplayFrames++;
                Rumble_SetUpdateEnabled(true);

                if (this->actorCtx.freezeFlashTimer && (this->actorCtx.freezeFlashTimer-- < 5)) {
                    PRINTF("FINISH=%d\n", this->actorCtx.freezeFlashTimer);

                    if ((this->actorCtx.freezeFlashTimer > 0) && ((this->actorCtx.freezeFlashTimer % 2) != 0)) {
                        this->envCtx.fillScreen = true;
                        this->envCtx.screenFillColor[0] = this->envCtx.screenFillColor[1] =
                            this->envCtx.screenFillColor[2] = 150;
                        this->envCtx.screenFillColor[3] = 80;
                    } else {
                        this->envCtx.fillScreen = false;
                    }
                } else {
                    PLAY_LOG(3606);
                    Room_ProcessRoomRequest(this, &this->roomCtx);

                    PLAY_LOG(3612);
                    CollisionCheck_AT(this, &this->colChkCtx);

                    PLAY_LOG(3618);
                    CollisionCheck_OC(this, &this->colChkCtx);

                    PLAY_LOG(3624);
                    CollisionCheck_Damage(this, &this->colChkCtx);

                    PLAY_LOG(3631);
                    CollisionCheck_ClearContext(this, &this->colChkCtx);

                    PLAY_LOG(3637);

                    if (!this->haltAllActors) {
                        sHobRoomResetActiveRoom = sHobRoomResetPendingRoom;
                        sHobRoomResetPendingRoom = -1;

                        Actor_UpdateAll(this, &this->actorCtx);

                        sHobRoomResetActiveRoom = -1;
                    }

                    PLAY_LOG(3643);
                    Cutscene_UpdateManual(this, &this->csCtx);

                    PLAY_LOG(3648);
                    Cutscene_UpdateScripted(this, &this->csCtx);

                    PLAY_LOG(3651);
                    Effect_UpdateAll(this);

                    PLAY_LOG(3657);
                    EffectSs_UpdateAll(this);

                    PLAY_LOG(3662);
                }
            } else {
                Rumble_SetUpdateEnabled(false);
            }

            PLAY_LOG(3672);
            func_80095AA0(this, &this->roomCtx.curRoom, &input[1], 0);

            PLAY_LOG(3675);
            func_80095AA0(this, &this->roomCtx.prevRoom, &input[1], 1);

            PLAY_LOG(3677);

            if (this->viewpoint != VIEWPOINT_NONE) {
                // NEW: scene viewpoint follows the selected gameplay scheme.
                if (CHECK_BTN_ALL(HobInput_GetGameplayPress(&input[0]), BTN_CUP)) {
                    // END NEW
                    if (IS_PAUSED(&this->pauseCtx)) {
                        PRINTF(VT_FGCOL(CYAN) T("カレイドスコープ中につき視点変更を禁止しております\n",
                                                "Changing viewpoint is prohibited due to the kaleidoscope\n") VT_RST);
                    } else if (Player_InCsMode(this)) {
                        PRINTF(VT_FGCOL(CYAN) T("デモ中につき視点変更を禁止しております\n",
                                                "Changing viewpoint is prohibited during the cutscene\n") VT_RST);
                    } else if (R_SCENE_CAM_TYPE == SCENE_CAM_TYPE_FIXED_SHOP_VIEWPOINT) {
                        SFX_PLAY_CENTERED(NA_SE_SY_ERROR);
                    } else {
                        // C-Up toggle for houses, move between pivot camera and fixed camera
                        // Toggle viewpoint between VIEWPOINT_LOCKED and VIEWPOINT_PIVOT
                        Play_SetViewpoint(this, this->viewpoint ^ (VIEWPOINT_LOCKED ^ VIEWPOINT_PIVOT));
                    }
                }

                Play_RequestViewpointBgCam(this);
            }

            PLAY_LOG(3708);
            Skybox_Update(&this->skyboxCtx);

            PLAY_LOG(3716);

            if (IS_PAUSED(&this->pauseCtx)) {
                PLAY_LOG(3721);
                KaleidoScopeCall_Update(this);
            } else if (this->gameOverCtx.state != GAMEOVER_INACTIVE) {
                PLAY_LOG(3727);
                GameOver_Update(this);
            } else {
                PLAY_LOG(3733);
                Message_Update(this);
            }

            PLAY_LOG(3737);

            PLAY_LOG(3742);
            Interface_Update(this);

            PLAY_LOG(3765);
            AnimTaskQueue_Update(this, &this->animTaskQueue);

            PLAY_LOG(3771);
            SfxSource_UpdateAll(this);

            PLAY_LOG(3777);
            Letterbox_Update(R_UPDATE_RATE);

#if ENABLE_NEW_LETTERBOX
            ShrinkWindow_Update(R_UPDATE_RATE);
#endif

            PLAY_LOG(3783);
            TransitionFade_Update(&this->transitionFadeFlash, R_UPDATE_RATE);
        } else {
            goto skip;
        }
    }

    PLAY_LOG(3799);

skip:
    PLAY_LOG(3801);

    //! @bug If frame advancing or during tile transitions, isPaused will be used uninitialized.
    if (!isPaused || IS_DEBUG_CAM_ENABLED) {
        s32 i;

        this->nextCamId = this->activeCamId;

        PLAY_LOG(3806);

        for (i = 0; i < NUM_CAMS; i++) {
            if ((i != this->nextCamId) && (this->cameraPtrs[i] != NULL)) {
                PLAY_LOG(3809);
                Camera_Update(this->cameraPtrs[i]);
            }
        }

        Camera_Update(this->cameraPtrs[this->nextCamId]);

        PLAY_LOG(3814);
    }

    PLAY_LOG(3816);
    Environment_Update(this, &this->envCtx, &this->lightCtx, &this->pauseCtx, &this->msgCtx, &this->gameOverCtx,
                       this->state.gfxCtx);

    if (IS_MOTION_BLUR_ENABLED && ENABLE_MOTION_BLUR_DEBUG) {
        // motion blur testing controls
        if (CHECK_BTN_ALL(this->state.input[0].press.button, BTN_DUP)) {
            R_MOTION_BLUR_ENABLED ^= 1;
        }
        if (R_MOTION_BLUR_ENABLED != 0) {
            if (CHECK_BTN_ALL(this->state.input[0].cur.button, BTN_DRIGHT)) {
                R_MOTION_BLUR_ALPHA++;
                if (R_MOTION_BLUR_ALPHA > 255) {
                    R_MOTION_BLUR_ALPHA = 255;
                }
            } else if (CHECK_BTN_ALL(this->state.input[0].cur.button, BTN_DLEFT)) {
                R_MOTION_BLUR_ALPHA--;
                if (R_MOTION_BLUR_ALPHA < 0) {
                    R_MOTION_BLUR_ALPHA = 0;
                }
            }
        }
    }

#if CAN_INCLUDE_EXAMPLE_SCENE
    if (this->sceneId == SCENE_EXAMPLE) {
        if (CHECK_BTN_ALL(this->state.input[0].cur.button, BTN_Z | BTN_R) &&
            CHECK_BTN_ALL(this->state.input[0].press.button, BTN_A) && !Play_InCsMode(this)) {
            Cutscene_SetScript(this, gExampleCS);
            gSaveContext.cutsceneTrigger = 1;
        }

#if ENABLE_CUTSCENE_IMPROVEMENTS
        if (!Play_InCsMode(this)) {
            // get the additional cutscene id and use it if the value is not -1
            s16 optCsId = CutsceneManager_GetAdditionalCsId(0);
            s16 csId = optCsId >= 0 ? optCsId : 0;

            // check if the cutscene is the next on the queue, if it is play it,
            // otherwise add it to the queue when the D-Left is pressed while L and Z are held
            if (CutsceneManager_IsNext(csId)) {
                CutsceneManager_Start(csId, &GET_PLAYER(this)->actor);
            } else if (CHECK_BTN_ALL(this->state.input[0].cur.button, BTN_L | BTN_Z) &&
                       CHECK_BTN_ALL(this->state.input[0].press.button, BTN_DLEFT)) {
                CutsceneManager_Queue(csId);
            }
        }
#endif
    }
#endif
}

void Play_DrawOverlayElements(PlayState* this) {
#if PLATFORM_N64
    s32 pad;
#endif

    if (IS_PAUSED(&this->pauseCtx)) {
        KaleidoScopeCall_Draw(this);
    }

    if (gSaveContext.gameMode == GAMEMODE_NORMAL) {
        Interface_Draw(this);
    }

    Message_Draw(this);

    if (this->gameOverCtx.state != GAMEOVER_INACTIVE) {
        GameOver_FadeInLights(this);
    }
}

#if IS_MOTION_BLUR_ENABLED
void PreRender_MotionBlurOpaque(PreRender* this, Gfx** gfxP);
void PreRender_MotionBlur(PreRender* this, Gfx** gfxp, s32 alpha);

extern u16 (*gWorkBuf)[SCREEN_WIDTH * SCREEN_HEIGHT];

static u8 sMotionBlurStatus;

typedef enum {
    /* 0 */ MOTION_BLUR_OFF,
    /* 1 */ MOTION_BLUR_SETUP,
    /* 2 */ MOTION_BLUR_PROCESS
} MotionBlurStatus;

void Play_DrawMotionBlur(PlayState* this) {
    GraphicsContext* gfxCtx = this->state.gfxCtx;
    s32 alpha;
    Gfx* gfx;
    Gfx* gfxHead;

    if (R_MOTION_BLUR_PRIORITY_ENABLED) {
        alpha = R_MOTION_BLUR_PRIORITY_ALPHA;

        if (sMotionBlurStatus == MOTION_BLUR_OFF) {
            sMotionBlurStatus = MOTION_BLUR_SETUP;
        }
    } else if (R_MOTION_BLUR_ENABLED) {
        alpha = R_MOTION_BLUR_ALPHA;

        if (sMotionBlurStatus == MOTION_BLUR_OFF) {
            sMotionBlurStatus = MOTION_BLUR_SETUP;
        }
    } else {
        alpha = 0;
        sMotionBlurStatus = MOTION_BLUR_OFF;
    }

    if (sMotionBlurStatus != MOTION_BLUR_OFF) {
        OPEN_DISPS(gfxCtx, __FILE__, __LINE__);

        gfxHead = POLY_OPA_DISP;
        gfx = Gfx_Open(gfxHead);
        gSPDisplayList(OVERLAY_DISP++, gfx);

        this->pauseBgPreRender.fbuf = gfxCtx->curFrameBuffer;
        this->pauseBgPreRender.fbufSave = (u16*)gWorkBuf;

        if (sMotionBlurStatus == MOTION_BLUR_PROCESS) {
            PreRender_MotionBlur(&this->pauseBgPreRender, &gfx, alpha);
        } else {
            sMotionBlurStatus = MOTION_BLUR_PROCESS;
        }

        PreRender_MotionBlurOpaque(&this->pauseBgPreRender, &gfx);

        gSPEndDisplayList(gfx++);
        Gfx_Close(gfxHead, gfx);
        POLY_OPA_DISP = gfx;

        CLOSE_DISPS(gfxCtx, __FILE__, __LINE__);
    }
}

void Play_InitMotionBlur(PlayState* this) {
    R_MOTION_BLUR_ENABLED = false;
    R_MOTION_BLUR_PRIORITY_ENABLED = false;
    sMotionBlurStatus = MOTION_BLUR_OFF;
    this->csCtx.originalBlurAlpha = R_MOTION_BLUR_ALPHA = 0;
}

void Play_DestroyMotionBlur(void) {
    R_MOTION_BLUR_ENABLED = false;
    R_MOTION_BLUR_PRIORITY_ENABLED = false;
    sMotionBlurStatus = MOTION_BLUR_OFF;
}
#endif

void Play_SetMotionBlurAlpha(u32 alpha) {
#if IS_MOTION_BLUR_ENABLED
    R_MOTION_BLUR_ALPHA = alpha;
#endif
}

void Play_EnableMotionBlur(u32 alpha) {
#if IS_MOTION_BLUR_ENABLED
    R_MOTION_BLUR_ALPHA = alpha;
    R_MOTION_BLUR_ENABLED = true;
#endif
}

void Play_DisableMotionBlur(void) {
#if IS_MOTION_BLUR_ENABLED
    R_MOTION_BLUR_ENABLED = false;
#endif
}

#if IS_MOTION_BLUR_ENABLED
void Play_SetMotionBlurPriorityAlpha(u32 alpha) {
    R_MOTION_BLUR_PRIORITY_ALPHA = alpha;
}

void Play_EnableMotionBlurPriority(u32 alpha) {
    R_MOTION_BLUR_PRIORITY_ALPHA = alpha;
    R_MOTION_BLUR_PRIORITY_ENABLED = true;
}

void Play_DisableMotionBlurPriority(void) {
    R_MOTION_BLUR_PRIORITY_ENABLED = false;
}
#endif

// 100% multiplies the visible span by tan(45 degrees) / tan(22.5 degrees).
// Clamp the aim endpoint before blending, including for asymmetric axes.
static f32 Play_HobFovScale(s32 gameplay, s32 modifier, f32 aimWeight) {
    f32 aim = CLAMP(gameplay * modifier * 0.01f, 0.0f, 100.0f);
    f32 percent = gameplay + (aim - gameplay) * aimWeight;

    return 1.0f / (1.0f + 0.0141421356f * percent);
}

static void Play_HobApplyWorldView(PlayState* play) {
    Camera* camera = GET_ACTIVE_CAM(play);

    if ((sHobGameplayFovX || sHobGameplayFovY) && gHobFirstPersonActive && gHobFirstPersonViewReady &&
        (play->activeCamId == CAM_ID_MAIN) && (camera->mode == CAM_MODE_FIRST_PERSON) &&
        (camera->player != NULL) && (camera->player == GET_PLAYER(play)) && (camera->player->unk_6AD == 0) &&
        (play->csCtx.state == CS_STATE_IDLE) && (play->transitionMode == TRANS_MODE_OFF) && !IS_DEBUG_CAM_ENABLED) {
        f32 weight = Camera_HobAimWeight();

        View_ApplyScaled(&play->view, VIEW_ALL, Play_HobFovScale(sHobGameplayFovX, sHobAimingFovX, weight),
                         Play_HobFovScale(sHobGameplayFovY, sHobAimingFovY, weight));
    } else {
        View_Apply(&play->view, VIEW_ALL);
    }
}

void Play_Draw(PlayState* this) {
    GraphicsContext* gfxCtx = this->state.gfxCtx;
    Lights* sp228;
    Vec3f sp21C;

    OPEN_DISPS(gfxCtx, "../z_play.c", 3907);

    gSegments[4] = OS_K0_TO_PHYSICAL(this->objectCtx.slots[this->objectCtx.mainKeepSlot].segment);
    gSegments[5] = OS_K0_TO_PHYSICAL(this->objectCtx.slots[this->objectCtx.subKeepSlot].segment);
    gSegments[2] = OS_K0_TO_PHYSICAL(this->sceneSegment);

    gSPSegment(POLY_OPA_DISP++, 0x00, NULL);
    gSPSegment(POLY_XLU_DISP++, 0x00, NULL);
    gSPSegment(OVERLAY_DISP++, 0x00, NULL);

    gSPSegment(POLY_OPA_DISP++, 0x04, this->objectCtx.slots[this->objectCtx.mainKeepSlot].segment);
    gSPSegment(POLY_XLU_DISP++, 0x04, this->objectCtx.slots[this->objectCtx.mainKeepSlot].segment);
    gSPSegment(OVERLAY_DISP++, 0x04, this->objectCtx.slots[this->objectCtx.mainKeepSlot].segment);

    gSPSegment(POLY_OPA_DISP++, 0x05, this->objectCtx.slots[this->objectCtx.subKeepSlot].segment);
    gSPSegment(POLY_XLU_DISP++, 0x05, this->objectCtx.slots[this->objectCtx.subKeepSlot].segment);
    gSPSegment(OVERLAY_DISP++, 0x05, this->objectCtx.slots[this->objectCtx.subKeepSlot].segment);

    gSPSegment(POLY_OPA_DISP++, 0x02, this->sceneSegment);
    gSPSegment(POLY_XLU_DISP++, 0x02, this->sceneSegment);
    gSPSegment(OVERLAY_DISP++, 0x02, this->sceneSegment);

    {
        // Only clear the FB if there is no skybox or it is solid color
        s32 clearFB = this->skyboxId == SKYBOX_NONE || this->skyboxId == SKYBOX_UNSET_1D || this->envCtx.skyboxDisabled;

        // For no skybox, black background
        u8 clearR = 0;
        u8 clearG = 0;
        u8 clearB = 0;

        if (this->skyboxId == SKYBOX_UNSET_1D) {
            // Solid-color "skybox" matching fog color
            clearR = this->lightCtx.fogColor[0];
            clearG = this->lightCtx.fogColor[1];
            clearB = this->lightCtx.fogColor[2];
        }
        // Clear the fb only if we aren't drawing a skybox
        Gfx_SetupFrame(gfxCtx, clearFB, clearR, clearG, clearB);
    }

#if ENABLE_F3DEX3
    OcclusionPlane_Draw_Phase(this, OCCLUSION_PLANE_PHASE_START);
#endif

    if (!DEBUG_FEATURES || (R_HREG_MODE != HREG_MODE_PLAY) || R_PLAY_RUN_DRAW) {
#if ENABLE_NEW_LETTERBOX
        ShrinkWindow_Draw(gfxCtx);
#endif

        POLY_OPA_DISP = Play_SetFog(this, POLY_OPA_DISP);
        POLY_XLU_DISP = Play_SetFog(this, POLY_XLU_DISP);

        View_SetPerspective(&this->view, this->view.fovy, this->view.zNear, this->lightCtx.zFar);
        Play_HobApplyWorldView(this);

        // The billboard matrix temporarily stores the viewing matrix
        Matrix_MtxToMtxF(&this->view.viewing, &this->billboardMtxF);
        Matrix_MtxToMtxF(&this->view.projection, &this->viewProjectionMtxF);
        Matrix_Mult(&this->viewProjectionMtxF, MTXMODE_NEW);
        // The billboard is still a viewing matrix at this stage
        Matrix_Mult(&this->billboardMtxF, MTXMODE_APPLY);
        Matrix_Get(&this->viewProjectionMtxF);
        this->billboardMtxF.mf[0][3] = this->billboardMtxF.mf[1][3] = this->billboardMtxF.mf[2][3] =
            this->billboardMtxF.mf[3][0] = this->billboardMtxF.mf[3][1] = this->billboardMtxF.mf[3][2] = 0.0f;
        // This transpose is where the viewing matrix is properly converted into a billboard matrix
        Matrix_Transpose(&this->billboardMtxF);
        this->billboardMtx = Matrix_MtxFToMtx(MATRIX_CHECK_FLOATS(&this->billboardMtxF, "../z_play.c", 4005),
                                              GRAPH_ALLOC(gfxCtx, sizeof(Mtx)));

        gSPSegment(POLY_OPA_DISP++, 0x01, this->billboardMtx);

        if (!DEBUG_FEATURES || (R_HREG_MODE != HREG_MODE_PLAY) || R_PLAY_DRAW_COVER_ELEMENTS) {
            Gfx* gfxP;
            Gfx* sp1CC = POLY_OPA_DISP;

            gfxP = Gfx_Open(sp1CC);
            gSPDisplayList(OVERLAY_DISP++, gfxP);

            if ((this->transitionMode == TRANS_MODE_INSTANCE_RUNNING) ||
                (this->transitionMode == TRANS_MODE_INSTANCE_WAIT) || (this->transitionCtx.transitionType >= 56)) {
                View view;

                View_Init(&view, gfxCtx);
                view.flags = VIEW_VIEWPORT | VIEW_PROJECTION_ORTHO;

                SET_FULLSCREEN_VIEWPORT(&view);

                View_ApplyTo(&view, VIEW_ALL, &gfxP);
                this->transitionCtx.draw(&this->transitionCtx.instanceData, &gfxP);
            }

            TransitionFade_Draw(&this->transitionFadeFlash, &gfxP);
            TransitionFade_Draw(&sHobLinkWarpFade, &gfxP);

#if PLATFORM_N64
            if (gVisMonoColor.a != 0)
#else
            if (gVisMonoColor.a > 0)
#endif
            {
                gPlayVisMono.vis.primColor.rgba = gVisMonoColor.rgba;
                VisMono_Draw(&gPlayVisMono, &gfxP);
            }

            gSPEndDisplayList(gfxP++);
            Gfx_Close(sp1CC, gfxP);
            POLY_OPA_DISP = gfxP;
        }

        if (gTransitionTileState == TRANS_TILE_READY) {
            Gfx* sp88 = POLY_OPA_DISP;

            TransitionTile_Draw(&gTransitionTile, &sp88);
            POLY_OPA_DISP = sp88;
            goto Play_Draw_DrawOverlayElements;
        }

        PreRender_SetValues(&this->pauseBgPreRender, SCREEN_WIDTH, SCREEN_HEIGHT, gfxCtx->curFrameBuffer, gZBuffer);

        if (R_PAUSE_BG_PRERENDER_STATE == PAUSE_BG_PRERENDER_PROCESS) {
            // Wait for the previous frame's display list to be processed,
            // so that `pauseBgPreRender.fbufSave` and `pauseBgPreRender.cvgSave` are filled with the appropriate
            // content and can be used by `PreRender_ApplyFilters` below.
            Sched_FlushTaskQueue();

            if (ENABLE_PAUSE_BG_AA) {
                PreRender_ApplyFilters(&this->pauseBgPreRender);
            }

            R_PAUSE_BG_PRERENDER_STATE = PAUSE_BG_PRERENDER_READY;
        } else if (R_PAUSE_BG_PRERENDER_STATE >= PAUSE_BG_PRERENDER_MAX) {
            R_PAUSE_BG_PRERENDER_STATE = PAUSE_BG_PRERENDER_OFF;
        }

#if IS_MOTION_BLUR_ENABLED
        Play_DrawMotionBlur(this);
#endif

        if (R_PAUSE_BG_PRERENDER_STATE == PAUSE_BG_PRERENDER_READY) {
            Gfx* gfxP = POLY_OPA_DISP;

            PreRender_RestoreFramebuffer(&this->pauseBgPreRender, &gfxP);
            POLY_OPA_DISP = gfxP;

            goto Play_Draw_DrawOverlayElements;
        }

        if (!DEBUG_FEATURES || (R_HREG_MODE != HREG_MODE_PLAY) || R_PLAY_DRAW_SKYBOX) {
            if (this->skyboxId && (this->skyboxId != SKYBOX_UNSET_1D) && !this->envCtx.skyboxDisabled) {
                if ((this->skyboxId == SKYBOX_NORMAL_SKY) || (this->skyboxId == SKYBOX_CUTSCENE_MAP)) {
                    Environment_UpdateSkybox(this->skyboxId, &this->envCtx, &this->skyboxCtx);
                    Skybox_Draw(&this->skyboxCtx, gfxCtx, &this->lightCtx, this->skyboxId, this->envCtx.skyboxBlend,
                                this->view.eye.x, this->view.eye.y, this->view.eye.z);
                } else if (this->skyboxCtx.drawType == SKYBOX_DRAW_128) {
                    Skybox_Draw(&this->skyboxCtx, gfxCtx, &this->lightCtx, this->skyboxId, 0, this->view.eye.x,
                                this->view.eye.y, this->view.eye.z);
                }
            }
        }

        if (!DEBUG_FEATURES || (R_HREG_MODE != HREG_MODE_PLAY) ||
            (R_PLAY_DRAW_ENV_FLAGS & PLAY_ENV_DRAW_SUN_AND_MOON)) {
            if (!this->envCtx.sunMoonDisabled) {
                Environment_DrawSunAndMoon(this);
            }
        }

        if (!DEBUG_FEATURES || (R_HREG_MODE != HREG_MODE_PLAY) ||
            (R_PLAY_DRAW_ENV_FLAGS & PLAY_ENV_DRAW_SKYBOX_FILTERS)) {
            Environment_DrawSkyboxFilters(this);
        }

        // The Z buffer has to be cleared at some point before anything using it
        // is drawn (lighting strike is the first which does). But if we are
        // using F3DEX3's SPMemset to clear it, it should be done as late as
        // possible, after the RSP has already sent commands to the RDP for the
        // skybox or framebuffer clear. This is so that the RSP can clear the Z
        // buffer while the RDP is working on the framebuffer, without making
        // the RDP wait for new work to be available.
        Gfx_ClearZBuffer(gfxCtx);

#if ENABLE_F3DEX3
        OcclusionPlane_Draw_Phase(this, OCCLUSION_PLANE_PHASE_POST_SKY);
#endif

        if (!DEBUG_FEATURES || (R_HREG_MODE != HREG_MODE_PLAY) || (R_PLAY_DRAW_ENV_FLAGS & PLAY_ENV_DRAW_LIGHTNING)) {
            Environment_UpdateLightningStrike(this);
            Environment_DrawLightning(this, 0);
        }

        if (!DEBUG_FEATURES || (R_HREG_MODE != HREG_MODE_PLAY) || (R_PLAY_DRAW_ENV_FLAGS & PLAY_ENV_DRAW_LIGHTS)) {
            sp228 = LightContext_NewLights(&this->lightCtx, gfxCtx);
            Lights_BindAll(sp228, this->lightCtx.listHead, NULL);
            Lights_Draw(sp228, gfxCtx);
        }

        if (!DEBUG_FEATURES || (R_HREG_MODE != HREG_MODE_PLAY) || (R_PLAY_DRAW_ROOM_FLAGS != 0)) {
            if (VREG(94) == 0) {
                s32 roomDrawFlags;

                if (!DEBUG_FEATURES || (R_HREG_MODE != HREG_MODE_PLAY)) {
                    roomDrawFlags = ROOM_DRAW_OPA | ROOM_DRAW_XLU;
                } else {
                    roomDrawFlags = R_PLAY_DRAW_ROOM_FLAGS;
                }
                Scene_Draw(this);
                Room_Draw(this, &this->roomCtx.curRoom, roomDrawFlags & (ROOM_DRAW_OPA | ROOM_DRAW_XLU));
                Room_Draw(this, &this->roomCtx.prevRoom, roomDrawFlags & (ROOM_DRAW_OPA | ROOM_DRAW_XLU));
            }
        }

        if (!DEBUG_FEATURES || (R_HREG_MODE != HREG_MODE_PLAY) || R_PLAY_DRAW_SKYBOX) {
            if ((this->skyboxCtx.drawType != SKYBOX_DRAW_128) &&
                (GET_ACTIVE_CAM(this)->setting != CAM_SET_PREREND_FIXED)) {
                Vec3f quakeOffset;

                quakeOffset = Camera_GetQuakeOffset(GET_ACTIVE_CAM(this));
                // lightCtx arg is NULL here since this is responsible for prerendered backgrounds, in this case we
                // don't want them to be affected by fog
                Skybox_Draw(&this->skyboxCtx, gfxCtx, NULL, this->skyboxId, 0, this->view.eye.x + quakeOffset.x,
                            this->view.eye.y + quakeOffset.y, this->view.eye.z + quakeOffset.z);
            }
        }

        if (this->envCtx.precipitation[PRECIP_RAIN_CUR] != 0) {
            Environment_DrawRain(this, &this->view, gfxCtx);
        }

        if (!DEBUG_FEATURES || (R_HREG_MODE != HREG_MODE_PLAY) || (R_PLAY_DRAW_ROOM_FLAGS != 0)) {
            Environment_FillScreen(gfxCtx, 0, 0, 0, this->bgCoverAlpha, FILL_SCREEN_OPA);
        }

        if (!DEBUG_FEATURES || (R_HREG_MODE != HREG_MODE_PLAY) || R_PLAY_DRAW_ACTORS) {
            Actor_DrawAll(this, &this->actorCtx);
        }

        if (!DEBUG_FEATURES || (R_HREG_MODE != HREG_MODE_PLAY) || R_PLAY_DRAW_LENS_FLARES) {
            if (!this->envCtx.sunMoonDisabled) {
                sp21C.x = this->view.eye.x + this->envCtx.sunPos.x;
                sp21C.y = this->view.eye.y + this->envCtx.sunPos.y;
                sp21C.z = this->view.eye.z + this->envCtx.sunPos.z;
                Environment_DrawSunLensFlare(this, &this->envCtx, &this->view, gfxCtx, sp21C, 0);
            }
            Environment_DrawCustomLensFlare(this);
        }

        if (!DEBUG_FEATURES || (R_HREG_MODE != HREG_MODE_PLAY) || R_PLAY_DRAW_SCREEN_FILLS) {
            if (MREG(64) != 0) {
                Environment_FillScreen(gfxCtx, MREG(65), MREG(66), MREG(67), MREG(68),
                                       FILL_SCREEN_OPA | FILL_SCREEN_XLU);
            }

            switch (this->envCtx.fillScreen) {
                case 1:
                    Environment_FillScreen(gfxCtx, this->envCtx.screenFillColor[0], this->envCtx.screenFillColor[1],
                                           this->envCtx.screenFillColor[2], this->envCtx.screenFillColor[3],
                                           FILL_SCREEN_OPA | FILL_SCREEN_XLU);
                    break;
                default:
                    break;
            }
        }

        if (!DEBUG_FEATURES || (R_HREG_MODE != HREG_MODE_PLAY) || R_PLAY_DRAW_SANDSTORM) {
            if (this->envCtx.sandstormState != SANDSTORM_OFF) {
                Environment_DrawSandstorm(this, this->envCtx.sandstormState);
            }
        }

#if DEBUG_FEATURES && !NO_DEBUG_DISPLAY
        if ((R_HREG_MODE != HREG_MODE_PLAY) || R_PLAY_DRAW_DEBUG_OBJECTS) {
            DebugDisplay_DrawObjects(this);
        }
#endif

        if ((R_PAUSE_BG_PRERENDER_STATE == PAUSE_BG_PRERENDER_SETUP) || (gTransitionTileState == TRANS_TILE_SETUP)) {
            Gfx* gfxP = OVERLAY_DISP;

            // Copy the frame buffer contents at this point in the display list to the zbuffer
            // The zbuffer must then stay untouched until unpausing
            this->pauseBgPreRender.fbuf = gfxCtx->curFrameBuffer;
            this->pauseBgPreRender.fbufSave = (u16*)gZBuffer;
            PreRender_SaveFramebuffer(&this->pauseBgPreRender, &gfxP);
            if (R_PAUSE_BG_PRERENDER_STATE == PAUSE_BG_PRERENDER_SETUP) {
                this->pauseBgPreRender.cvgSave = (u8*)gfxCtx->curFrameBuffer;
                PreRender_DrawCoverage(&this->pauseBgPreRender, &gfxP);

                R_PAUSE_BG_PRERENDER_STATE = PAUSE_BG_PRERENDER_PROCESS;
            } else {
                gTransitionTileState = TRANS_TILE_PROCESS;
            }
            OVERLAY_DISP = gfxP;
            this->unk_121C7 = 2;
            R_GRAPH_TASKSET00_FLAGS |= 1;
            goto Play_Draw_skip;
        }

    Play_Draw_DrawOverlayElements:
#if ENABLE_F3DEX3
        OcclusionPlane_Draw_Phase(this, OCCLUSION_PLANE_PHASE_POST_3D);
#endif

        if (!DEBUG_FEATURES || (R_HREG_MODE != HREG_MODE_PLAY) || R_PLAY_DRAW_OVERLAY_ELEMENTS) {
            Play_DrawOverlayElements(this);
        }
    }

Play_Draw_skip:
    if (IS_MOTION_BLUR_ENABLED && ENABLE_MOTION_BLUR_DEBUG) {
        // motion blur testing display
        GfxPrint printer;
        Gfx* gfxRef;
        Gfx* gfx;

        gfxRef = POLY_OPA_DISP;
        gfx = Gfx_Open(POLY_OPA_DISP);
        gSPDisplayList(OVERLAY_DISP++, gfx);

        GfxPrint_Init(&printer);
        GfxPrint_Open(&printer, gfx);

        GfxPrint_SetColor(&printer, 255, 255, 55, 32);

        GfxPrint_SetPos(&printer, 6, 18);
        GfxPrint_Printf(&printer, "Motion Blur Enabled: %x", R_MOTION_BLUR_ENABLED);
        GfxPrint_SetPos(&printer, 6, 20);
        GfxPrint_Printf(&printer, "Motion Blur Alpha: %x", R_MOTION_BLUR_ALPHA);

        gfx = GfxPrint_Close(&printer);
        GfxPrint_Destroy(&printer);

        gSPEndDisplayList(gfx++);
        Gfx_Close(gfxRef, gfx);
        POLY_OPA_DISP = gfx;
    }

    if (this->view.unk_124 != 0) {
        Camera_Update(GET_ACTIVE_CAM(this));
        View_UpdateViewingMatrix(&this->view);
        this->view.unk_124 = 0;
        if (this->skyboxId && (this->skyboxId != SKYBOX_UNSET_1D) && !this->envCtx.skyboxDisabled) {
            Skybox_UpdateMatrix(&this->skyboxCtx, this->view.eye.x, this->view.eye.y, this->view.eye.z);
        }
    }
#if ENABLE_F3DEX3
    OcclusionPlane_Draw_PostCamUpdate(this);
#endif

    if (gHobCameraDiag.enabled) {
        if (gHobDebugMode == HOB_DEBUG_NONE) {
            GfxPrint printer;
            Gfx* gfxRef = POLY_OPA_DISP;
            Gfx* gfx = Gfx_Open(gfxRef);

            gSPDisplayList(OVERLAY_DISP++, gfx);
            GfxPrint_Init(&printer);
            GfxPrint_Open(&printer, gfx);
            HobDebug_DrawCamera(this, &printer);
            gfx = GfxPrint_Close(&printer);
            GfxPrint_Destroy(&printer);
            gSPEndDisplayList(gfx++);
            Gfx_Close(gfxRef, gfx);
            POLY_OPA_DISP = gfx;
        }
        gHobCameraDiag.calls = 0;
        gHobCameraDiag.firstState = gHobCameraDiag.function = gHobCameraDiag.peakTimer = -1;
        gHobCameraDiag.parallel = gHobCameraDiag.hidden = gHobCameraDiag.aiming = gHobCameraDiag.climbing = -1;
    }

    Camera_Finish(GET_ACTIVE_CAM(this));

    CLOSE_DISPS(gfxCtx, "../z_play.c", 4508);
}

void Play_Main(GameState* thisx) {
    PlayState* this = (PlayState*)thisx;

    D_8012D1F8 = &this->state.input[0];

#if DEBUG_FEATURES && !NO_DEBUG_DISPLAY
    DebugDisplay_Init();
#endif

    PLAY_LOG(4556);

    if (DEBUG_FEATURES && (R_HREG_MODE == HREG_MODE_PLAY) && (R_PLAY_INIT != HREG_MODE_PLAY)) {
        R_PLAY_RUN_UPDATE = true;
        R_PLAY_RUN_DRAW = true;
        R_PLAY_DRAW_SKYBOX = true;
        R_PLAY_DRAW_ROOM_FLAGS = (ROOM_DRAW_OPA | ROOM_DRAW_XLU);
        R_PLAY_DRAW_ACTORS = true;
        R_PLAY_DRAW_LENS_FLARES = true;
        R_PLAY_DRAW_SCREEN_FILLS = true;
        R_PLAY_DRAW_SANDSTORM = true;
        R_PLAY_DRAW_OVERLAY_ELEMENTS = true;
        R_PLAY_DRAW_ENV_FLAGS = (PLAY_ENV_DRAW_SKYBOX_FILTERS | PLAY_ENV_DRAW_SUN_AND_MOON | PLAY_ENV_DRAW_LIGHTNING |
                                 PLAY_ENV_DRAW_LIGHTS);
        HREG(91) = 1; // reg is not used in this mode
        R_PLAY_DRAW_COVER_ELEMENTS = true;
        R_PLAY_DRAW_DEBUG_OBJECTS = true;
        R_PLAY_INIT = HREG_MODE_PLAY;
    }

    if (!DEBUG_FEATURES || (R_HREG_MODE != HREG_MODE_PLAY) || R_PLAY_RUN_UPDATE) {
        Play_Update(this);
    }

    PLAY_LOG(4583);

    if (gHobToadCamera.active && (this->activeCamId == CAM_ID_MAIN) && (gHobToadCamera.fogReduction > 0) &&
        (this->lightCtx.fogNear < 1000)) {
        // Use the same fog for the room and actor display-list restores.
        s16 savedFogNear = this->lightCtx.fogNear;

        this->lightCtx.fogNear += (1000 - savedFogNear) * gHobToadCamera.fogReduction / 100;
        Play_Draw(this);
        this->lightCtx.fogNear = savedFogNear;
    } else {
        Play_Draw(this);
    }

    PLAY_LOG(4587);

#if ENABLE_CUTSCENE_IMPROVEMENTS
    CutsceneManager_Update();
    CutsceneManager_ClearWaiting();
#endif
}

// original name: "Game_play_demo_mode_check"
int Play_InCsMode(PlayState* this) {
    return (this->csCtx.state != CS_STATE_IDLE) || Player_InCsMode(this);
}

f32 func_800BFCB8(PlayState* this, MtxF* mf, Vec3f* pos) {
    CollisionPoly poly;
    f32 temp1;
    f32 temp2;
    f32 temp3;
    f32 floorY = BgCheck_AnyRaycastDown1(&this->colCtx, &poly, pos);

    if (floorY > BGCHECK_Y_MIN) {
        f32 nx = COLPOLY_GET_NORMAL(poly.normal.x);
        f32 ny = COLPOLY_GET_NORMAL(poly.normal.y);
        f32 nz = COLPOLY_GET_NORMAL(poly.normal.z);
        s32 pad[5];

        temp1 = sqrtf(1.0f - SQ(nx));

        if (temp1 != 0.0f) {
            temp2 = ny * temp1;
            temp3 = -nz * temp1;
        } else {
            temp3 = 0.0f;
            temp2 = 0.0f;
        }

        mf->xx = temp1;
        mf->yx = -nx * temp2;
        mf->zx = nx * temp3;
        mf->xy = nx;
        mf->yy = ny;
        mf->zy = nz;
        mf->yz = temp3;
        mf->zz = temp2;
        mf->wx = 0.0f;
        mf->wy = 0.0f;
        mf->xz = 0.0f;
        mf->wz = 0.0f;
        mf->xw = pos->x;
        mf->yw = floorY;
        mf->zw = pos->z;
        mf->ww = 1.0f;
    } else {
        mf->xy = 0.0f;
        mf->zx = 0.0f;
        mf->yx = 0.0f;
        mf->xx = 0.0f;
        mf->wz = 0.0f;
        mf->xz = 0.0f;
        mf->wy = 0.0f;
        mf->wx = 0.0f;
        mf->zz = 0.0f;
        mf->yz = 0.0f;
        mf->zy = 0.0f;
        mf->yy = 1.0f;
        mf->xw = pos->x;
        mf->yw = pos->y;
        mf->zw = pos->z;
        mf->ww = 1.0f;
    }

    return floorY;
}

void* Play_LoadFile(PlayState* this, RomFile* file) {
    u32 size;
    void* allocp;

    size = file->vromEnd - file->vromStart;
    allocp = GAME_STATE_ALLOC(&this->state, size, "../z_play.c", 4692);
    DMA_REQUEST_SYNC(allocp, file->vromStart, size, "../z_play.c", 4694);

    return allocp;
}

#if PLATFORM_N64
void* Play_LoadFileFromDiskDrive(PlayState* this, RomFile* file) {
    u32 size;
    void* allocp;

    size = file->vromEnd - file->vromStart;
    allocp = GAME_STATE_ALLOC(&this->state, size, "../z_play.c", UNK_LINE);
    func_801C7C1C(allocp, file->vromStart, size);

    return allocp;
}
#endif

void Play_InitEnvironment(PlayState* this, s16 skyboxId) {
    Skybox_Init(&this->state, &this->skyboxCtx, skyboxId);
    Environment_Init(this, &this->envCtx, 0);
}

void Play_InitScene(PlayState* this, s32 spawn) {
    this->spawn = spawn;

    this->playerEntry = NULL;
    this->unk_11DFC = NULL;
    this->spawnList = NULL;
    this->exitList = NULL;
    this->naviQuestHints = NULL;
    this->pathList = NULL;

#if ENABLE_ANIMATED_MATERIALS
    this->sceneMaterialAnims = NULL;
    this->sceneMaterialAnimCamParams = MATERIAL_CAM_PARAMS(ANIM_MAT_CAMERA_TYPE_NONE, false);
    this->sceneAnimMatCtx.stateList = NULL;
    this->sceneAnimMatPolyCtx.polyBackupList = NULL;
#endif

#if ENABLE_CUTSCENE_IMPROVEMENTS
    this->actorCsCamList = NULL;
#endif

    this->numActorEntries = 0;

    Object_InitContext(this, &this->objectCtx);
    LightContext_Init(this, &this->lightCtx);
    Scene_ResetTransitionActorList(&this->state, &this->transitionActors);
    Room_Init(this, &this->roomCtx.curRoom);
    R_SCENE_CAM_TYPE = SCENE_CAM_TYPE_DEFAULT;
    gSaveContext.worldMapArea = WORLD_MAP_AREA_HYRULE_FIELD;
    Scene_ExecuteCommands(this, this->sceneSegment);
    Play_InitEnvironment(this, this->skyboxId);

#if ENABLE_ANIMATED_MATERIALS
    AnimatedMat_Init(&this->state, &this->sceneAnimMatCtx, &this->sceneAnimMatPolyCtx, this->sceneMaterialAnims);
#endif
}

void Play_SpawnScene(PlayState* this, s32 sceneId, s32 spawn) {
    SceneTableEntry* scene;
    UNUSED_NDEBUG u32 size;

#if PLATFORM_N64
    if ((B_80121220 != NULL) && (B_80121220->unk_48 != NULL)) {
        scene = B_80121220->unk_48(sceneId, gSceneTable);
    } else {
        scene = &gSceneTable[sceneId];
        scene->unk_13 = 0;
    }
#else
    scene = &gSceneTable[sceneId];
    scene->unk_13 = 0;
#endif

    this->loadedScene = scene;
    this->sceneId = sceneId;
    this->sceneDrawConfig = scene->drawConfig;

    PRINTF("\nSCENE SIZE %fK\n", (scene->sceneFile.vromEnd - scene->sceneFile.vromStart) / 1024.0f);

#if ENABLE_MM_TITLE_CARDS
    this->msgCtx.titleCardInfo = &sDefaultTitleCard;
#endif

#if PLATFORM_N64
    if ((B_80121220 != NULL) && (scene->unk_12 > 0)) {
        this->sceneSegment = Play_LoadFileFromDiskDrive(this, &scene->sceneFile);
        scene->unk_13 = 1;
    } else {
        this->sceneSegment = Play_LoadFile(this, &scene->sceneFile);
        scene->unk_13 = 0;
    }
#else
    this->sceneSegment = Play_LoadFile(this, &scene->sceneFile);
    scene->unk_13 = 0;
#endif

    ASSERT(this->sceneSegment != NULL, "this->sceneSegment != NULL", "../z_play.c", 4960);

    gSegments[2] = OS_K0_TO_PHYSICAL(this->sceneSegment);

    Play_InitScene(this, spawn);

#if PLATFORM_N64
    if ((B_80121220 != NULL) && (B_80121220->unk_0C != NULL)) {
        B_80121220->unk_0C(this);
    }
#endif

    size = Room_SetupFirstRoom(this, &this->roomCtx);

    PRINTF("ROOM SIZE=%fK\n", size / 1024.0f);
}

void Play_GetScreenPos(PlayState* this, Vec3f* src, Vec3f* dest) {
    f32 w;

    Matrix_Mult(&this->viewProjectionMtxF, MTXMODE_NEW);
    Matrix_MultVec3f(src, dest);

    w = this->viewProjectionMtxF.ww + (this->viewProjectionMtxF.wx * src->x + this->viewProjectionMtxF.wy * src->y +
                                       this->viewProjectionMtxF.wz * src->z);

    dest->x = (SCREEN_WIDTH / 2) + ((dest->x / w) * (SCREEN_WIDTH / 2));
    dest->y = (SCREEN_HEIGHT / 2) - ((dest->y / w) * (SCREEN_HEIGHT / 2));
}

s16 Play_CreateSubCamera(PlayState* this) {
    s16 camId;

    for (camId = CAM_ID_SUB_FIRST; camId < NUM_CAMS; camId++) {
        if (this->cameraPtrs[camId] == NULL) {
            break;
        }
    }

    if (camId == NUM_CAMS) {
        PRINTF(VT_COL(RED, WHITE) "camera control: error: fulled sub camera system area\n" VT_RST);
        return CAM_ID_NONE;
    }

    PRINTF("camera control: " VT_BGCOL(CYAN) " " VT_COL(WHITE, BLUE) " create new sub camera [%d] " VT_BGCOL(
               CYAN) " " VT_RST "\n",
           camId);

    this->cameraPtrs[camId] = &this->subCameras[camId - CAM_ID_SUB_FIRST];
    Camera_Init(this->cameraPtrs[camId], &this->view, &this->colCtx, this);
    this->cameraPtrs[camId]->camId = camId;

    return camId;
}

s32 Play_GetActiveCamId(PlayState* this) {
    return this->activeCamId;
}

s16 Play_ChangeCameraStatus(PlayState* this, s16 camId, s16 status) {
    s16 camIdx = (camId == CAM_ID_NONE) ? this->activeCamId : camId;

    if (status == CAM_STAT_ACTIVE) {
        this->activeCamId = camIdx;
    }

    return Camera_ChangeStatus(this->cameraPtrs[camIdx], status);
}

void Play_ClearCamera(PlayState* this, s16 camId) {
    s16 camIdx = (camId == CAM_ID_NONE) ? this->activeCamId : camId;

    if (camIdx == CAM_ID_MAIN) {
        PRINTF(VT_COL(RED, WHITE) "camera control: error: never clear camera !!\n" VT_RST);
    }

    if (this->cameraPtrs[camIdx] != NULL) {
        Camera_ChangeStatus(this->cameraPtrs[camIdx], CAM_STAT_UNK100);
        this->cameraPtrs[camIdx] = NULL;
        PRINTF("camera control: " VT_BGCOL(CYAN) " " VT_COL(WHITE, BLUE) " clear sub camera [%d] " VT_BGCOL(
                   CYAN) " " VT_RST "\n",
               camIdx);
    } else {
        PRINTF(VT_COL(RED, WHITE) "camera control: error: camera No.%d already cleared\n" VT_RST, camIdx);
    }
}

void Play_ClearAllSubCameras(PlayState* this) {
    s16 subCamId;

    for (subCamId = CAM_ID_SUB_FIRST; subCamId < NUM_CAMS; subCamId++) {
        if (this->cameraPtrs[subCamId] != NULL) {
            Play_ClearCamera(this, subCamId);
        }
    }

    this->activeCamId = CAM_ID_MAIN;
}

Camera* Play_GetCamera(PlayState* this, s16 camId) {
    s16 camIdx = (camId == CAM_ID_NONE) ? this->activeCamId : camId;

    return this->cameraPtrs[camIdx];
}

s32 Play_SetCameraAtEye(PlayState* this, s16 camId, Vec3f* at, Vec3f* eye) {
    s32 successBits = 0;
    s16 camIdx = (camId == CAM_ID_NONE) ? this->activeCamId : camId;
    Camera* camera = this->cameraPtrs[camIdx];
    Player* player;

    successBits |= Camera_SetViewParam(camera, CAM_VIEW_AT, at);
    successBits <<= 1;
    successBits |= Camera_SetViewParam(camera, CAM_VIEW_EYE, eye);

    camera->dist = Math3D_Vec3f_DistXYZ(at, eye);

    player = camera->player;
    if (player != NULL) {
        camera->playerToAtOffset.x = at->x - player->actor.world.pos.x;
        camera->playerToAtOffset.y = at->y - player->actor.world.pos.y;
        camera->playerToAtOffset.z = at->z - player->actor.world.pos.z;
    } else {
        camera->playerToAtOffset.x = camera->playerToAtOffset.y = camera->playerToAtOffset.z = 0.0f;
    }

    camera->atLERPStepScale = 0.01f;

    return successBits;
}

s32 Play_SetCameraAtEyeUp(PlayState* this, s16 camId, Vec3f* at, Vec3f* eye, Vec3f* up) {
    s32 successBits = 0;
    s16 camIdx = (camId == CAM_ID_NONE) ? this->activeCamId : camId;
    Camera* camera = this->cameraPtrs[camIdx];
    Player* player;

    successBits |= Camera_SetViewParam(camera, CAM_VIEW_AT, at);
    successBits <<= 1;
    successBits |= Camera_SetViewParam(camera, CAM_VIEW_EYE, eye);
    successBits <<= 1;
    successBits |= Camera_SetViewParam(camera, CAM_VIEW_UP, up);

    camera->dist = Math3D_Vec3f_DistXYZ(at, eye);

    player = camera->player;
    if (player != NULL) {
        camera->playerToAtOffset.x = at->x - player->actor.world.pos.x;
        camera->playerToAtOffset.y = at->y - player->actor.world.pos.y;
        camera->playerToAtOffset.z = at->z - player->actor.world.pos.z;
    } else {
        camera->playerToAtOffset.x = camera->playerToAtOffset.y = camera->playerToAtOffset.z = 0.0f;
    }

    camera->atLERPStepScale = 0.01f;

    return successBits;
}

s32 Play_SetCameraFov(PlayState* this, s16 camId, f32 fov) {
    s32 successBits = Camera_SetViewParam(this->cameraPtrs[camId], CAM_VIEW_FOV, &fov) & 1;

    if (1) {}
    return successBits;
}

s32 Play_SetCameraRoll(PlayState* this, s16 camId, s16 roll) {
    s16 camIdx = (camId == CAM_ID_NONE) ? this->activeCamId : camId;
    Camera* camera = this->cameraPtrs[camIdx];

    camera->roll = roll;

    return 1;
}

void Play_CopyCamera(PlayState* this, s16 destCamId, s16 srcCamId) {
    s16 srcCamId2 = (srcCamId == CAM_ID_NONE) ? this->activeCamId : srcCamId;
    s16 destCamId1 = (destCamId == CAM_ID_NONE) ? this->activeCamId : destCamId;

    Camera_Copy(this->cameraPtrs[destCamId1], this->cameraPtrs[srcCamId2]);
}

/**
 * Initializes camera data centered around Player, and applies the requested setting.
 */
s32 Play_InitCameraDataUsingPlayer(PlayState* this, s16 camId, Player* player, s16 setting) {
    Camera* camera;
    s16 camIdx = (camId == CAM_ID_NONE) ? this->activeCamId : camId;

    camera = this->cameraPtrs[camIdx];
    Camera_InitDataUsingPlayer(camera, player);
    return Camera_RequestSetting(camera, setting);
}

s32 Play_RequestCameraSetting(PlayState* this, s16 camId, s16 setting) {
    return Camera_RequestSetting(Play_GetCamera(this, camId), setting);
}

/**
 * Smoothly return control from a sub camera to the main camera by moving the subCamera's eye, at, fov through
 * interpolation from the initial subCam viewParams to the target mainCam viewParams over `duration`.
 * Setting the `duration` to 0 or less will instantly return control to the main camera.
 * This will also clear every sub camera.
 */
void Play_ReturnToMainCam(PlayState* this, s16 camId, s16 duration) {
    s16 camIdx = (camId == CAM_ID_NONE) ? this->activeCamId : camId;
    s16 subCamId;

    Play_ClearCamera(this, camIdx);

    for (subCamId = CAM_ID_SUB_FIRST; subCamId < NUM_CAMS; subCamId++) {
        if (this->cameraPtrs[subCamId] != NULL) {
            PRINTF(VT_COL(RED, WHITE) "camera control: error: return to main, other camera left. %d cleared!!\n" VT_RST,
                   subCamId);
            Play_ClearCamera(this, subCamId);
        }
    }

    if (duration <= 0) {
        Play_ChangeCameraStatus(this, CAM_ID_MAIN, CAM_STAT_ACTIVE);
        this->cameraPtrs[CAM_ID_MAIN]->childCamId = this->cameraPtrs[CAM_ID_MAIN]->parentCamId = CAM_ID_MAIN;
    } else {
        OnePointCutscene_Init(this, 1020, duration, NULL, CAM_ID_MAIN);
    }
}

s16 Play_GetCameraUID(PlayState* this, s16 camId) {
    Camera* camera = this->cameraPtrs[camId];

    if (camera != NULL) {
        return camera->uid;
    } else {
        return -1;
    }
}

// Unused, purpose is unclear (also unused and unclear in MM)
s16 func_800C09D8(PlayState* this, s16 camId, s16 uid) {
    Camera* camera = this->cameraPtrs[camId];

    if (camera != NULL) {
        return 0;
    }

    //! @bug this code is only reached if `camera` is NULL.
    if (camera->uid != uid) {
        return 0;
    } else if (camera->status != CAM_STAT_ACTIVE) {
        return 2;
    } else {
        return 1;
    }
}

void Play_SaveSceneFlags(PlayState* this) {
    SavedSceneFlags* savedSceneFlags = &gSaveContext.save.info.sceneFlags[this->sceneId];

    savedSceneFlags->chest = this->actorCtx.flags.chest;
    savedSceneFlags->swch = this->actorCtx.flags.swch;
    savedSceneFlags->clear = this->actorCtx.flags.clear;
    savedSceneFlags->collect = this->actorCtx.flags.collect;
}

void Play_SetRespawnData(PlayState* this, s32 respawnMode, s16 entranceIndex, s32 roomIndex, s32 playerParams,
                         Vec3f* pos, s16 yaw) {
    RespawnData* respawnData = &gSaveContext.respawn[respawnMode];

    respawnData->entranceIndex = entranceIndex;
    respawnData->roomIndex = roomIndex;
    respawnData->pos = *pos;
    respawnData->yaw = yaw;
    respawnData->playerParams = playerParams;
    respawnData->tempSwchFlags = this->actorCtx.flags.tempSwch;
    respawnData->tempCollectFlags = this->actorCtx.flags.tempCollect;
}

void Play_SetupRespawnPoint(PlayState* this, s32 respawnMode, s32 playerParams) {
    Player* player = GET_PLAYER(this);
    s32 entranceIndex;
    s8 roomIndex;

    if ((this->sceneId != SCENE_FAIRYS_FOUNTAIN) && (this->sceneId != SCENE_GROTTOS)) {
        roomIndex = this->roomCtx.curRoom.num;
        entranceIndex = gSaveContext.save.entranceIndex;
        Play_SetRespawnData(this, respawnMode, entranceIndex, roomIndex, playerParams, &player->actor.world.pos,
                            player->actor.shape.rot.y);
    }
}

void Play_TriggerVoidOut(PlayState* this) {
    gSaveContext.respawn[RESPAWN_MODE_DOWN].tempSwchFlags = this->actorCtx.flags.tempSwch;
    gSaveContext.respawn[RESPAWN_MODE_DOWN].tempCollectFlags = this->actorCtx.flags.tempCollect;
    gSaveContext.respawnFlag = 1;
    this->transitionTrigger = TRANS_TRIGGER_START;
    this->nextEntranceIndex = gSaveContext.respawn[RESPAWN_MODE_DOWN].entranceIndex;
    this->transitionType = TRANS_TYPE_FADE_BLACK;
}

void Play_LoadToLastEntrance(PlayState* this) {
    gSaveContext.respawnFlag = -1;
    this->transitionTrigger = TRANS_TRIGGER_START;

    if ((this->sceneId == SCENE_GANONS_TOWER_COLLAPSE_INTERIOR) ||
        (this->sceneId == SCENE_GANONS_TOWER_COLLAPSE_EXTERIOR) ||
        (this->sceneId == SCENE_INSIDE_GANONS_CASTLE_COLLAPSE) || (this->sceneId == SCENE_GANON_BOSS)) {
        this->nextEntranceIndex = ENTR_GANONS_TOWER_COLLAPSE_EXTERIOR_0;
        Item_Give(this, ITEM_SWORD_MASTER);
#if OOT_VERSION >= PAL_1_1
    } else if ((gSaveContext.save.entranceIndex == ENTR_HYRULE_FIELD_11) ||
               (gSaveContext.save.entranceIndex == ENTR_HYRULE_FIELD_12) ||
               (gSaveContext.save.entranceIndex == ENTR_HYRULE_FIELD_13) ||
               (gSaveContext.save.entranceIndex == ENTR_HYRULE_FIELD_15)) {
        // Avoid re-triggering the hop over Lon Lon fence cutscenes
        this->nextEntranceIndex = ENTR_HYRULE_FIELD_6;
#endif
    } else {
        this->nextEntranceIndex = gSaveContext.save.entranceIndex;
    }

    this->transitionType = TRANS_TYPE_FADE_BLACK;
}

void Play_TriggerRespawn(PlayState* this) {
    Play_SetupRespawnPoint(this, RESPAWN_MODE_DOWN, PLAYER_PARAMS(PLAYER_START_MODE_IDLE, PLAYER_START_BG_CAM_DEFAULT));
    Play_LoadToLastEntrance(this);
}

int Play_CamIsNotFixed(PlayState* this) {
    // SCENE_CAM_TYPE_FIXED_SHOP_VIEWPOINT was probably intended to be in this condition,
    // but the room shape type check handles all shop cases regardless
    return (this->roomCtx.curRoom.roomShape->base.type != ROOM_SHAPE_TYPE_IMAGE) &&
           (R_SCENE_CAM_TYPE != SCENE_CAM_TYPE_FIXED_TOGGLE_VIEWPOINT) && (R_SCENE_CAM_TYPE != SCENE_CAM_TYPE_FIXED) &&
           (R_SCENE_CAM_TYPE != SCENE_CAM_TYPE_FIXED_MARKET) && (this->sceneId != SCENE_CASTLE_COURTYARD_GUARDS_DAY);
}

int FrameAdvance_IsEnabled(PlayState* this) {
    return ARE_FRAMERATE_OPTIONS_ENABLED ? !!this->frameAdvCtx.enabled : false;
}

s32 func_800C0D34(PlayState* this, Actor* actor, s16* yaw) {
    TransitionActorEntry* transitionActor;
    s32 frontRoom;

    if (actor->category != ACTORCAT_DOOR) {
        return 0;
    }

    transitionActor = &this->transitionActors.list[GET_TRANSITION_ACTOR_INDEX(actor)];
    frontRoom = transitionActor->sides[0].room;

    if (frontRoom == transitionActor->sides[1].room) {
        return 0;
    }

    if (frontRoom == actor->room) {
        *yaw = actor->shape.rot.y;
    } else {
        *yaw = actor->shape.rot.y + 0x8000;
    }

    return 1;
}

s32 func_800C0DB4(PlayState* this, Vec3f* pos) {
    WaterBox* waterBox;
    CollisionPoly* poly;
    Vec3f waterSurfacePos;
    s32 bgId;

    waterSurfacePos = *pos;

    if (WaterBox_GetSurface1(this, &this->colCtx, waterSurfacePos.x, waterSurfacePos.z, &waterSurfacePos.y,
                             &waterBox) == true &&
        pos->y < waterSurfacePos.y &&
        BgCheck_EntityRaycastDown3(&this->colCtx, &poly, &bgId, &waterSurfacePos) != BGCHECK_Y_MIN) {
        return true;
    } else {
        return false;
    }
}

#if ENABLE_CUTSCENE_IMPROVEMENTS
u16 Play_GetActorCsCamSetting(PlayState* this, s32 csCamDataIndex) {
    ActorCsCamInfo* actorCsCamList = &this->actorCsCamList[csCamDataIndex];

    return actorCsCamList->setting;
}

Vec3s* Play_GetActorCsCamFuncData(PlayState* this, s32 csCamDataIndex) {
    ActorCsCamInfo* actorCsCamList = &this->actorCsCamList[csCamDataIndex];

    return SEGMENTED_TO_VIRTUAL(actorCsCamList->actorCsCamFuncData);
}
#endif

