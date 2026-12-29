// Host-side control-flow test. Real game reset/sequence functions are mocked;
// the two included modules are exactly the ones compiled by the ROM.
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>
#include <stddef.h>

typedef int32_t s32;
typedef uint32_t u32;
typedef uint16_t u16;
typedef uint8_t u8;
typedef int8_t s8;
#define ULTRA64_H
#include "hob_audio_debug.h"
#include "controller.h"

#define ARRAY_COUNT(a) ((s32)(sizeof(a) / sizeof((a)[0])))
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))
#define SFX_BANK(id) (((id) >> 12) & 7)
#define SFX_FLAG 0x800
#define DEFINE_SFX(_0, id, _2, _3, _4, _5) id,
enum {
    NA_SE_NONE,
    NA_SE_PL_BASE = 0x7FF,
#include "tables/sfx/playerbank_table.h"
    NA_SE_IT_BASE = 0x17FF,
#include "tables/sfx/itembank_table.h"
    NA_SE_EV_BASE = 0x27FF,
#include "tables/sfx/environmentbank_table.h"
    NA_SE_EN_BASE = 0x37FF,
#include "tables/sfx/enemybank_table.h"
    NA_SE_SY_BASE = 0x47FF,
#include "tables/sfx/systembank_table.h"
    NA_SE_OC_BASE = 0x57FF,
#include "tables/sfx/ocarinabank_table.h"
    NA_SE_VO_BASE = 0x67FF,
#include "tables/sfx/voicebank_table.h"
};
#undef DEFINE_SFX
enum { SOUND_SETTING_STEREO, SOUND_SETTING_MONO, SOUND_SETTING_HEADSET, SOUND_SETTING_SURROUND };
enum { SOUND_OUTPUT_STEREO, SOUND_OUTPUT_HEADSET, SOUND_OUTPUT_SURROUND, SOUND_OUTPUT_MONO };
enum { SEQ_PLAYER_BGM_MAIN, SEQ_PLAYER_FANFARE, SEQ_PLAYER_SFX };
enum { NA_BGM_NATURE_AMBIENCE = 1, NA_BGM_MAX = 128, NA_BGM_DISABLED = 0xFFFF, NATURE_ID_NONE = 19 };
#define IS_AUDIO_DEBUG_ENABLED 1
#define SEQCMD_OP_RESET_AUDIO_HEAP 0xFu
#define SEQCMD_OP_MASK 0xF0000000u

typedef struct SequencePlayer { s32 enabled; void* channels[16]; } SequencePlayer;
static struct { SequencePlayer seqPlayers[4]; u8 specId, resetStatus; } gAudioCtx;
static int channel;
#define IS_SEQUENCE_CHANNEL_VALID(p) ((p) == &channel)
static struct { s32 samplingFrequency; } gAudioSpecs[18];
static u8 gAudioSpecId, gSfxChannelLayout, gStartSeqDisabled, D_80133418, gSfxBankMuted[7], gAudioSfxSwapOff;
static s8 sSoundOutputMode = SOUND_OUTPUT_MONO, sAudioEnvReverb = 42, sAudioCodeReverb = 7;
static u8 sAudioBaseFilter = 3, sAudioExtraFilter = 4, sAudioBaseFilter2 = 5, sAudioExtraFilter2 = 6;
static u16 mockMainSeq = 10, live, queued;
static int resetSpec = -1, resetLayout, playCount, stopCount, resetCount, restartCount;
static int Audio_IsSeqCmdNotQueued(u32 value, u32 mask) { (void)value; (void)mask; return resetSpec < 0; }
static u16 Audio_GetActiveSeqId(u8 player) { assert(player == SEQ_PLAYER_BGM_MAIN); return mockMainSeq; }
static void Audio_SetSfxBanksMute(u16 mask) { for (int i=0;i<7;i++) gSfxBankMuted[i]=(mask>>i)&1; }
#define SEQCMD_RESET_AUDIO_HEAP(layout, spec) do { resetSpec = (spec); resetLayout = (layout); } while (0)
#define SEQCMD_PLAY_SEQUENCE(player, fade, args, seq) do { assert((player)==SEQ_PLAYER_BGM_MAIN && (fade)==0); mockMainSeq=(seq)|((args)<<8); restartCount++; } while (0)
static void Audio_ProcessSeqCmds(void) {
    if (resetSpec >= 0) {
        gAudioSpecId = resetSpec;
        gSfxChannelLayout = resetLayout;
        gAudioCtx.resetStatus = 5;
        gAudioCtx.seqPlayers[SEQ_PLAYER_SFX].enabled = 0;
        D_80133418 = 1;
        resetSpec = -1;
        mockMainSeq = NA_BGM_DISABLED;
        live = queued = 0;
        Audio_SetSfxBanksMute(0);
        resetCount++;
    }
}
static void acknowledge_reset(void) {
    gAudioCtx.specId = gAudioSpecId;
    gAudioCtx.resetStatus = 0;
    D_80133418 = 0;
    gAudioCtx.seqPlayers[SEQ_PLAYER_SFX].enabled = 1;
    gAudioCtx.seqPlayers[SEQ_PLAYER_SFX].channels[0] = &channel;
}
static void AudioThread_ScheduleProcessCmds(void) {}
static void Audio_UpdateActiveSequences(void) {}
static void Audio_ProcessSfxRequests(void) { if (queued) { live=queued; queued=0; } }
static void func_800F8F88(void) {}
static void Audio_SetEnvReverb(s8 v) { sAudioEnvReverb=v; }
static void Audio_SetSoundOutputMode(u8 setting) {
    static const u8 mode[] = {SOUND_OUTPUT_STEREO,SOUND_OUTPUT_MONO,SOUND_OUTPUT_HEADSET,SOUND_OUTPUT_SURROUND};
    sSoundOutputMode=mode[setting];
}
static void Audio_PlayNatureAmbienceSequence(u8 nature) { assert(nature<NATURE_ID_NONE); mockMainSeq=1; restartCount++; }
static int Audio_IsSfxPlaying(u16 id) { return live==id; }
static void Audio_StopSfxById(u16 id) { assert(live==id); live=0; stopCount++; }
static void play(u16 id) { assert(!gSfxBankMuted[SFX_BANK(id)] && !D_80133418); queued=id; playCount++; }
#define SFX_PLAY_CENTERED(id) play(id)
#include "../../../src/audio/game/hob_audio_debug.inc.c"

// Minimal UI adapter: tests actual catalog walking, not a reconstruction.
typedef struct Input { struct { u16 button; } cur, press; } Input;
typedef struct PlayState {
    struct { int paused; } pauseCtx;
    struct { int msgMode; } msgCtx;
    struct { int state; } gameOverCtx;
    struct { int status; } roomCtx;
    struct { u8 natureAmbienceId; } sceneSequences;
    int transitionMode, transitionTrigger;
} PlayState;
typedef int GfxPrint;
#define IS_PAUSED(ctx) ((ctx)->paused)
#define MSGMODE_NONE 0
#define GAMEOVER_INACTIVE 0
#define TRANS_MODE_OFF 0
#define TRANS_TRIGGER_OFF 0
#define TRANS_TILE_OFF 0
static int gTransitionTileState;
enum { HOB_DEBUG_NONE, HOB_DEBUG_MENU, HOB_DEBUG_SFX };
static int gHobDebugMode;
static int Play_InCsMode(PlayState* p) { (void)p; return 0; }
static void GfxPrint_SetPos(GfxPrint* p, int x, int y) { (void)p;(void)x;(void)y; }
static void GfxPrint_SetColor(GfxPrint* p,int r,int g,int b,int a) { (void)p;(void)r;(void)g;(void)b;(void)a; }
static void GfxPrint_Printf(GfxPrint* p,const char* fmt,...) { (void)p;(void)fmt; }
#include "../../../src/code/hob_sfx_viewer.inc.c"

static void tick(void) { if (!D_80133418 && sHobAudioState != HOB_AUDIO_IDLE) HobAudioDebug_AudioUpdate(); }
static void check_muted(void) { for(int i=0;i<7;i++) assert(gSfxBankMuted[i]); }

int main(void) {
    int named=0;
    PlayState p={0};
    Input input={0};
    GfxPrint printer=0;
    for(int i=0;i<ARRAY_COUNT(sHobSfxCatalog);i++) if(HobSfxViewer_IsNamed(i)) named++;
    assert(named==1153);
    assert(ARRAY_COUNT(sHobSfxSpecNames)==18);
    for(int i=0;i<7;i++) {
        HobSfxViewer_ChangeBank(1);
        assert(HobSfxViewer_IsNamed(sHobSfxIndex));
        int bank=SFX_BANK(sHobSfxCatalog[sHobSfxIndex].id);
        HobSfxViewer_Step(-16);
        assert(SFX_BANK(sHobSfxCatalog[sHobSfxIndex].id)==bank && HobSfxViewer_IsNamed(sHobSfxIndex));
        HobSfxViewer_Step(16);
        assert(SFX_BANK(sHobSfxCatalog[sHobSfxIndex].id)==bank);
    }
    acknowledge_reset();
    Audio_SetSfxBanksMute(0x15);
    p.roomCtx.status=1;
    assert(!HobSfxViewer_Begin(&p));
    p.roomCtx.status=0;
    assert(HobSfxViewer_Begin(&p));
    assert(sHobSfxCatalog[sHobSfxIndex].id==0x6880);
    check_muted();
    tick();
    assert(sHobAudioState==HOB_AUDIO_WAIT && resetCount==1);
    check_muted();
    HobAudioDebug_Play(0x6880,96);
    tick();
    assert(playCount==0);
    acknowledge_reset();
    tick();
    assert(sHobAudioState==HOB_AUDIO_READY && sSoundOutputMode==SOUND_OUTPUT_STEREO);
    HobAudioDebug_Play(0x6880,96);
    tick();
    assert(playCount==1 && HobAudioDebug_IsPlaying() && sAudioEnvReverb==96);
    check_muted();
    HobAudioDebug_Play(0x4809,0);
    tick();
    assert(stopCount==1 && playCount==1);
    tick();
    assert(playCount==2 && live==0x4809);
    HobAudioDebug_Stop();
    tick();
    assert(!HobAudioDebug_IsPlaying() && stopCount==2);
    // Spec 16 must actually become ready before playing at the new rate.
    HobAudioDebug_SetSpec(16);
    tick();
    assert(sHobAudioState==HOB_AUDIO_WAIT && resetCount==2);
    acknowledge_reset();
    tick();
    assert(sHobAudioState==HOB_AUDIO_READY && gAudioSpecId==16);
    HobAudioDebug_Play(0x6880,127);
    tick();
    assert(playCount==3 && sAudioEnvReverb==127);
    // Exit while a subsequent spec change is awaiting acknowledgement.
    HobAudioDebug_SetSpec(7);
    tick();
    assert(sHobAudioState==HOB_AUDIO_WAIT && resetCount==3);
    HobAudioDebug_End();
    tick();
    assert(resetCount==3 && sHobAudioState==HOB_AUDIO_WAIT);
    acknowledge_reset();
    tick();
    assert(sHobAudioState==HOB_AUDIO_RESTORE_WAIT && resetCount==4 && gAudioSpecId==0);
    check_muted();
    acknowledge_reset();
    tick();
    assert(sHobAudioState==HOB_AUDIO_IDLE && mockMainSeq==10 && restartCount==1);
    assert(sSoundOutputMode==SOUND_OUTPUT_MONO && sAudioEnvReverb==42 && sAudioCodeReverb==7);
    assert(sAudioBaseFilter==3 && sAudioExtraFilter==4 && sAudioBaseFilter2==5 && sAudioExtraFilter2==6);
    assert(!gAudioSfxSwapOff && !gStartSeqDisabled);
    for(int i=0;i<7;i++) assert(gSfxBankMuted[i]==((0x15>>i)&1));
    HobSfxViewer_Update(&input);
    HobSfxViewer_Draw(&printer);
    puts("[PASS] 1153 named IDs, 18 specs, bank navigation, settled-entry gate");
    puts("[PASS] mute admission, reset wait, isolated play, retrigger, stop, exit during reset, settings and main BGM restore");
    return 0;
}
