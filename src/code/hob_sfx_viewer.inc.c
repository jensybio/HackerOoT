// Included by z_play.c. Catalog uses the same enum tables as SFX Lab.
typedef struct HobSfxViewerEntry {
    u16 id;
    const char* name;
} HobSfxViewerEntry;

#define DEFINE_SFX(_0, id, _2, _3, _4, _5) { id, #id },
static const HobSfxViewerEntry sHobSfxCatalog[] = {
#include "tables/sfx/playerbank_table.h"
#include "tables/sfx/itembank_table.h"
#include "tables/sfx/environmentbank_table.h"
#include "tables/sfx/enemybank_table.h"
#include "tables/sfx/systembank_table.h"
#include "tables/sfx/ocarinabank_table.h"
#include "tables/sfx/voicebank_table.h"
};
#undef DEFINE_SFX

#define Z64_SPEC(id, name) name,
static const char* sHobSfxSpecNames[] = {
#include "../../tools/z64-audio-engine/include/spec_names.inc"
};
#undef Z64_SPEC

static const char* sHobSfxBankNames[] = {
    "Player", "Item", "Environment", "Enemy", "System", "Ocarina", "Voice",
};

static const u16 sHobSfxTestIds[] = {
    NA_SE_VO_ZORABAN_GIRL_HELLO,
    NA_SE_EN_DEADHAND_BITE,
    NA_SE_SY_DECIDE,
    NA_SE_SY_CURSOR,
    NA_SE_IT_SWORD_SWING,
    NA_SE_EV_WIND_TRAP,
    NA_SE_PL_MAGIC_WIND_NORMAL,
};

static s32 sHobSfxIndex;
static s32 sHobSfxRow = 1;
static s32 sHobSfxSpec;
static s32 sHobSfxEcho;
static s32 sHobSfxExitToMenu;
static s32 sHobSfxEntryBlocked;

static s32 HobSfxViewer_IsNamed(s32 index) {
    const char* name = sHobSfxCatalog[index].name;

    // Match the native catalog's DUMMY exclusion without a second ID list.
    while (*name != '\0') {
        if ((name[0] == 'D') && (name[1] == 'U') && (name[2] == 'M') &&
            (name[3] == 'M') && (name[4] == 'Y')) {
            return false;
        }
        name++;
    }
    return true;
}

static void HobSfxViewer_SelectId(u16 id) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(sHobSfxCatalog); i++) {
        if ((sHobSfxCatalog[i].id == id) && HobSfxViewer_IsNamed(i)) {
            sHobSfxIndex = i;
            return;
        }
    }
}

static void HobSfxViewer_ChangeBank(s32 delta) {
    s32 i;
    s32 bank = (SFX_BANK(sHobSfxCatalog[sHobSfxIndex].id) + delta + 7) % 7;

    for (i = 0; i < ARRAY_COUNT(sHobSfxCatalog); i++) {
        if ((SFX_BANK(sHobSfxCatalog[i].id) == bank) && HobSfxViewer_IsNamed(i)) {
            sHobSfxIndex = i;
            return;
        }
    }
}

static void HobSfxViewer_Step(s32 delta) {
    s32 direction = (delta < 0) ? -1 : 1;
    s32 bank = SFX_BANK(sHobSfxCatalog[sHobSfxIndex].id);
    s32 count = ARRAY_COUNT(sHobSfxCatalog);
    s32 remaining = (delta < 0) ? -delta : delta;
    s32 i = sHobSfxIndex;

    while (remaining > 0) {
        i = (i + direction + count) % count;
        if ((SFX_BANK(sHobSfxCatalog[i].id) == bank) && HobSfxViewer_IsNamed(i)) {
            sHobSfxIndex = i;
            remaining--;
        }
    }
}

static void HobSfxViewer_NextTest(void) {
    s32 i;
    u16 id = sHobSfxCatalog[sHobSfxIndex].id;

    for (i = 0; i < ARRAY_COUNT(sHobSfxTestIds); i++) {
        if (sHobSfxTestIds[i] == id) {
            HobSfxViewer_SelectId(sHobSfxTestIds[(i + 1) % ARRAY_COUNT(sHobSfxTestIds)]);
            return;
        }
    }
    HobSfxViewer_SelectId(sHobSfxTestIds[0]);
}

static s32 HobSfxViewer_Begin(PlayState* play) {
    // Freeze only an ordinary, settled gameplay frame, not room loading,
    // a message, the pause menu, game over or a cutscene.
    if (IS_PAUSED(&play->pauseCtx) || (play->msgCtx.msgMode != MSGMODE_NONE) ||
        (play->gameOverCtx.state != GAMEOVER_INACTIVE) || Play_InCsMode(play) ||
        (play->transitionMode != TRANS_MODE_OFF) || (play->transitionTrigger != TRANS_TRIGGER_OFF) ||
        (gTransitionTileState != TRANS_TILE_OFF) || (play->roomCtx.status != 0) ||
        !HobAudioDebug_Begin(sHobSfxSpec, play->sceneSequences.natureAmbienceId)) {
        sHobSfxEntryBlocked = true;
        return false;
    }

    HobSfxViewer_SelectId(NA_SE_VO_ZORABAN_GIRL_HELLO);
    sHobSfxRow = 1;
    sHobSfxExitToMenu = false;
    sHobSfxEntryBlocked = false;
    return true;
}

static void HobSfxViewer_Update(Input* input) {
    s32 delta = 0;
    u16 press = input->press.button;
    HobAudioDebugState state = HobAudioDebug_GetState();

    if (state == HOB_AUDIO_IDLE) {
        gHobDebugMode = sHobSfxExitToMenu ? HOB_DEBUG_MENU : HOB_DEBUG_NONE;
        return;
    }
    if (((input->cur.button & BTN_L) && (press & BTN_DUP)) || (press & BTN_START)) {
        sHobSfxExitToMenu = (press & BTN_START) != 0;
        HobAudioDebug_End();
        return;
    }
    if (state != HOB_AUDIO_READY) {
        return;
    }

    if (press & BTN_DUP) {
        sHobSfxRow = (sHobSfxRow + 3) % 4;
    } else if (press & BTN_DDOWN) {
        sHobSfxRow = (sHobSfxRow + 1) % 4;
    }
    if (press & BTN_DLEFT) {
        delta = -1;
    } else if (press & BTN_DRIGHT) {
        delta = 1;
    }

    if (delta != 0) {
        switch (sHobSfxRow) {
            case 0:
                HobAudioDebug_Stop();
                HobSfxViewer_ChangeBank(delta);
                break;
            case 1:
                HobAudioDebug_Stop();
                HobSfxViewer_Step(delta * ((input->cur.button & BTN_Z) ? 16 : 1));
                break;
            case 2:
                sHobSfxSpec = (sHobSfxSpec + delta + ARRAY_COUNT(sHobSfxSpecNames)) %
                              ARRAY_COUNT(sHobSfxSpecNames);
                HobAudioDebug_SetSpec(sHobSfxSpec);
                return;
            case 3:
                sHobSfxEcho += delta * ((input->cur.button & BTN_Z) ? 16 : 1);
                sHobSfxEcho = CLAMP(sHobSfxEcho, 0, 127);
                break;
        }
    }
    if (press & BTN_R) {
        HobAudioDebug_Stop();
        HobSfxViewer_NextTest();
    }
    if (press & BTN_CUP) {
        // Reset the current spec to clear any lingering reverb tail.
        HobAudioDebug_SetSpec(sHobSfxSpec);
        return;
    }
    if (press & BTN_B) {
        HobAudioDebug_Stop();
    } else if (press & BTN_A) {
        HobAudioDebug_Play(sHobSfxCatalog[sHobSfxIndex].id, sHobSfxEcho);
    }
}

static void HobSfxViewer_Row(GfxPrint* printer, s32 row, s32 y) {
    GfxPrint_SetPos(printer, 3, y);
    if (sHobSfxRow == row) {
        GfxPrint_SetColor(printer, 255, 220, 80, 255);
        GfxPrint_Printf(printer, "> ");
    } else {
        GfxPrint_SetColor(printer, 255, 255, 255, 255);
        GfxPrint_Printf(printer, "  ");
    }
}

static void HobSfxViewer_Draw(GfxPrint* printer) {
    const HobSfxViewerEntry* entry = &sHobSfxCatalog[sHobSfxIndex];
    HobAudioDebugState state = HobAudioDebug_GetState();
    const char* status;

    GfxPrint_SetPos(printer, 3, 8);
    GfxPrint_SetColor(printer, 100, 220, 255, 255);
    GfxPrint_Printf(printer, "SFX Viewer - Centered / Stereo");
    HobSfxViewer_Row(printer, 0, 10);
    GfxPrint_Printf(printer, "Bank: %s", sHobSfxBankNames[SFX_BANK(entry->id)]);
    HobSfxViewer_Row(printer, 1, 11);
    GfxPrint_Printf(printer, "SFX ID: 0x%04X", entry->id);
    GfxPrint_SetPos(printer, 5, 12);
    GfxPrint_Printf(printer, "%.32s", entry->name);
    // All symbols are ASCII; show the remainder on its own line.
    {
        s32 i = 0;
        while ((i < 32) && entry->name[i]) {
            i++;
        }
        if (entry->name[i]) {
            GfxPrint_SetPos(printer, 5, 13);
            GfxPrint_Printf(printer, "%s", entry->name + i);
        }
    }
    HobSfxViewer_Row(printer, 2, 15);
    GfxPrint_Printf(printer, "Spec: %02d %s", sHobSfxSpec, sHobSfxSpecNames[sHobSfxSpec]);
    HobSfxViewer_Row(printer, 3, 16);
    GfxPrint_Printf(printer, "Room Echo: %3d / 127", sHobSfxEcho);

    GfxPrint_SetColor(printer, 100, 220, 255, 255);
    GfxPrint_SetPos(printer, 3, 18);
    GfxPrint_Printf(printer, "Rate: %d Hz / Full", gAudioSpecs[sHobSfxSpec].samplingFrequency);
    if ((state == HOB_AUDIO_RESTORE) || (state == HOB_AUDIO_RESTORE_WAIT)) {
        status = "Restoring scene audio";
    } else if (state != HOB_AUDIO_READY) {
        status = "Loading audio spec...";
    } else if (HobAudioDebug_IsPlaying()) {
        status = "Playing";
    } else {
        status = "Ready (tails may remain)";
    }
    GfxPrint_SetPos(printer, 3, 19);
    GfxPrint_Printf(printer, "%s", status);

    GfxPrint_SetColor(printer, 200, 200, 200, 255);
    GfxPrint_SetPos(printer, 3, 21);
    GfxPrint_Printf(printer, "D-Up/Down: Row  Left/Right: Value");
    GfxPrint_SetPos(printer, 3, 22);
    GfxPrint_Printf(printer, "Z + Left/Right: Step 16");
    GfxPrint_SetPos(printer, 3, 23);
    GfxPrint_Printf(printer, "A: Play  B: Stop  R: Test sounds");
    GfxPrint_SetPos(printer, 3, 24);
    GfxPrint_Printf(printer, "C-Up: Clear tail  Start: Back");
    GfxPrint_SetPos(printer, 3, 25);
    GfxPrint_Printf(printer, "L+D-Up: Exit  (Gameplay frozen)");
}
