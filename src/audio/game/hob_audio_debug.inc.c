// Included by general.c: graph-thread-only reference transport.
// No changes to the synthesis, sequence interpreter or SFX manager.
#include "hob_audio_debug.h"

static HobAudioDebugState sHobAudioState = HOB_AUDIO_IDLE;
static u8 sHobAudioTargetSpec;
static u8 sHobAudioExitRequested;
static u8 sHobAudioStopRequested;
static u16 sHobAudioPendingId;
static u8 sHobAudioPendingEcho;
static u16 sHobAudioPlayingId;

static struct {
    u8 spec;
    u8 layout;
    u8 muteMask;
    u8 seqDisabled;
    u8 soundSetting;
    s8 envReverb;
    s8 codeReverb;
    u8 baseFilter;
    u8 extraFilter;
    u8 baseFilter2;
    u8 extraFilter2;
    u16 mainSeq;
    u8 natureId;
#if IS_AUDIO_DEBUG_ENABLED
    u8 swapOff;
#endif
} sHobAudioSaved;

HobAudioDebugState HobAudioDebug_GetState(void) {
    return sHobAudioState;
}

s32 HobAudioDebug_Begin(u8 spec, u8 natureId) {
    s32 i;

    if ((sHobAudioState != HOB_AUDIO_IDLE) || (spec >= ARRAY_COUNT(gAudioSpecs)) ||
        D_80133418 || gAudioCtx.resetStatus || !gAudioCtx.seqPlayers[SEQ_PLAYER_SFX].enabled ||
        !Audio_IsSeqCmdNotQueued((u32)SEQCMD_OP_RESET_AUDIO_HEAP << 28, SEQCMD_OP_MASK)) {
        return false;
    }

    sHobAudioSaved.spec = gAudioSpecId;
    sHobAudioSaved.layout = gSfxChannelLayout;
    sHobAudioSaved.seqDisabled = gStartSeqDisabled;
    sHobAudioSaved.muteMask = 0;
    for (i = 0; i < 7; i++) {
        if (gSfxBankMuted[i]) {
            sHobAudioSaved.muteMask |= 1 << i;
        }
    }
    switch (sSoundOutputMode) {
        case SOUND_OUTPUT_MONO:
            sHobAudioSaved.soundSetting = SOUND_SETTING_MONO;
            break;
        case SOUND_OUTPUT_HEADSET:
            sHobAudioSaved.soundSetting = SOUND_SETTING_HEADSET;
            break;
        case SOUND_OUTPUT_SURROUND:
            sHobAudioSaved.soundSetting = SOUND_SETTING_SURROUND;
            break;
        default:
            sHobAudioSaved.soundSetting = SOUND_SETTING_STEREO;
            break;
    }
    sHobAudioSaved.envReverb = sAudioEnvReverb;
    sHobAudioSaved.codeReverb = sAudioCodeReverb;
    sHobAudioSaved.baseFilter = sAudioBaseFilter;
    sHobAudioSaved.extraFilter = sAudioExtraFilter;
    sHobAudioSaved.baseFilter2 = sAudioBaseFilter2;
    sHobAudioSaved.extraFilter2 = sAudioExtraFilter2;
    sHobAudioSaved.mainSeq = Audio_GetActiveSeqId(SEQ_PLAYER_BGM_MAIN);
    sHobAudioSaved.natureId = natureId;
#if IS_AUDIO_DEBUG_ENABLED
    sHobAudioSaved.swapOff = gAudioSfxSwapOff;
    gAudioSfxSwapOff = true;
#endif

    // Mute admission of unrelated SFX before draw runs. Reset clears old
    // sounds, music, reverb history, and the bank mute bits.
    Audio_SetSfxBanksMute(0x7F);
    gStartSeqDisabled = true;
    sHobAudioExitRequested = false;
    sHobAudioStopRequested = false;
    sHobAudioPendingId = NA_SE_NONE;
    sHobAudioPlayingId = NA_SE_NONE;
    sHobAudioTargetSpec = spec;
    sHobAudioState = HOB_AUDIO_RESET;
    return true;
}

void HobAudioDebug_SetSpec(u8 spec) {
    if ((sHobAudioState == HOB_AUDIO_READY) && !sHobAudioExitRequested && (spec < ARRAY_COUNT(gAudioSpecs))) {
        sHobAudioTargetSpec = spec;
        sHobAudioState = HOB_AUDIO_RESET;
    }
}

void HobAudioDebug_Play(u16 id, u8 echo) {
    if ((sHobAudioState == HOB_AUDIO_READY) && !sHobAudioExitRequested &&
        (SFX_BANK(id) < 7) && (id & SFX_FLAG) && (echo <= 127)) {
        sHobAudioPendingId = id;
        sHobAudioPendingEcho = echo;
    }
}

void HobAudioDebug_Stop(void) {
    sHobAudioPendingId = NA_SE_NONE;
    sHobAudioStopRequested = true;
}

void HobAudioDebug_End(void) {
    if (sHobAudioState != HOB_AUDIO_IDLE) {
        sHobAudioExitRequested = true;
        HobAudioDebug_Stop();
    }
}

s32 HobAudioDebug_IsPlaying(void) {
    return (sHobAudioState == HOB_AUDIO_READY) && (sHobAudioPlayingId != NA_SE_NONE) &&
           Audio_IsSfxPlaying(sHobAudioPlayingId);
}

static s32 HobAudioDebug_SequenceReady(u8 spec) {
    SequencePlayer* player = &gAudioCtx.seqPlayers[SEQ_PLAYER_SFX];

    return (gAudioSpecId == spec) && (gAudioCtx.specId == spec) && !gAudioCtx.resetStatus &&
           player->enabled && (player->channels[0] != NULL) && IS_SEQUENCE_CHANNEL_VALID(player->channels[0]);
}

static void HobAudioDebug_Reset(u8 spec, u8 layout, HobAudioDebugState next) {
    sHobAudioPendingId = NA_SE_NONE;
    sHobAudioPlayingId = NA_SE_NONE;
    sHobAudioStopRequested = false;
    SEQCMD_RESET_AUDIO_HEAP(layout, spec);
    Audio_ProcessSeqCmds();
    // Audio_ResetSfx, called by the reset command, unmutes all banks.
    Audio_SetSfxBanksMute(0x7F);
    gStartSeqDisabled = true;
    AudioThread_ScheduleProcessCmds();
    sHobAudioState = next;
}

static void HobAudioDebug_Restore(void) {
    u16 mainSeq = sHobAudioSaved.mainSeq;

    Audio_SetSoundOutputMode(sHobAudioSaved.soundSetting);
    sAudioEnvReverb = sHobAudioSaved.envReverb;
    sAudioCodeReverb = sHobAudioSaved.codeReverb;
    sAudioBaseFilter = sHobAudioSaved.baseFilter;
    sAudioExtraFilter = sHobAudioSaved.extraFilter;
    sAudioBaseFilter2 = sHobAudioSaved.baseFilter2;
    sAudioExtraFilter2 = sHobAudioSaved.extraFilter2;
#if IS_AUDIO_DEBUG_ENABLED
    gAudioSfxSwapOff = sHobAudioSaved.swapOff;
#endif
    Audio_SetSfxBanksMute(sHobAudioSaved.muteMask);
    gStartSeqDisabled = sHobAudioSaved.seqDisabled;

    // A heap reset cannot resume an exact sequence cursor. Restart the
    // previous main track/scene ambience; transient sub/fanfare/SFX are gone.
    if (!gStartSeqDisabled && (mainSeq != NA_BGM_DISABLED)) {
        if ((mainSeq & 0xFF) == NA_BGM_NATURE_AMBIENCE) {
            if (sHobAudioSaved.natureId < NATURE_ID_NONE) {
                Audio_PlayNatureAmbienceSequence(sHobAudioSaved.natureId);
            }
        } else if ((mainSeq & 0xFF) < NA_BGM_MAX) {
            SEQCMD_PLAY_SEQUENCE(SEQ_PLAYER_BGM_MAIN, 0, mainSeq >> 8, mainSeq & 0xFF);
        }
    }
    Audio_ProcessSeqCmds();
    Audio_UpdateActiveSequences();
    AudioThread_ScheduleProcessCmds();
    sHobAudioState = HOB_AUDIO_IDLE;
}

// Called only after the stock func_800FAD34 heap-reset handshake has returned
// zero. During the handshake, that stock function alone advances the reset.
static void HobAudioDebug_AudioUpdate(void) {
    Audio_SetSfxBanksMute(0x7F);
    gStartSeqDisabled = true;

    if (sHobAudioExitRequested && ((sHobAudioState == HOB_AUDIO_RESET) ||
                                  (sHobAudioState == HOB_AUDIO_READY))) {
        sHobAudioState = HOB_AUDIO_RESTORE;
    }

    switch (sHobAudioState) {
        case HOB_AUDIO_RESET:
            HobAudioDebug_Reset(sHobAudioTargetSpec, 0, HOB_AUDIO_WAIT);
            return;

        case HOB_AUDIO_WAIT:
            if (!HobAudioDebug_SequenceReady(sHobAudioTargetSpec)) {
                return;
            }
            if (sHobAudioExitRequested) {
                HobAudioDebug_Reset(sHobAudioSaved.spec, sHobAudioSaved.layout, HOB_AUDIO_RESTORE_WAIT);
                return;
            }
            Audio_SetSoundOutputMode(SOUND_SETTING_STEREO);
            Audio_SetEnvReverb(0);
            sAudioCodeReverb = 0;
            sAudioBaseFilter = sAudioBaseFilter2 = 0;
            sAudioExtraFilter = sAudioExtraFilter2 = 0;
            sHobAudioState = HOB_AUDIO_READY;
            break;

        case HOB_AUDIO_RESTORE:
            HobAudioDebug_Reset(sHobAudioSaved.spec, sHobAudioSaved.layout, HOB_AUDIO_RESTORE_WAIT);
            return;

        case HOB_AUDIO_RESTORE_WAIT:
            if (HobAudioDebug_SequenceReady(sHobAudioSaved.spec)) {
                HobAudioDebug_Restore();
            }
            return;

        case HOB_AUDIO_READY:
            if ((sHobAudioPlayingId != NA_SE_NONE) &&
                !Audio_IsSfxPlaying(sHobAudioPlayingId)) {
                sHobAudioPlayingId = NA_SE_NONE;
            }
            if (sHobAudioStopRequested || ((sHobAudioPendingId != NA_SE_NONE) &&
                                           (sHobAudioPlayingId != NA_SE_NONE))) {
                if (sHobAudioPlayingId != NA_SE_NONE) {
                    Audio_StopSfxById(sHobAudioPlayingId);
                    sHobAudioPlayingId = NA_SE_NONE;
                }
                // Let the stop reach the sequence before a new trigger.
                sHobAudioStopRequested = false;
            } else if (sHobAudioPendingId != NA_SE_NONE) {
                Audio_SetEnvReverb(sHobAudioPendingEcho);
                // Admission mask is checked only when enqueueing a request;
                // it does not mute an already-playing bank.
                Audio_SetSfxBanksMute(0);
                SFX_PLAY_CENTERED(sHobAudioPendingId);
                Audio_SetSfxBanksMute(0x7F);
                sHobAudioPlayingId = sHobAudioPendingId;
                sHobAudioPendingId = NA_SE_NONE;
            }
            break;

        default:
            return;
    }
    Audio_ProcessSfxRequests();
    Audio_ProcessSeqCmds();
    func_800F8F88();
    Audio_UpdateActiveSequences();
    AudioThread_ScheduleProcessCmds();
}
