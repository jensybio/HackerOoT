// Reviewed, centered steady-state gameplay profiles. One game tick is
// nominally 1/20 s; advance in PCM time rather than browser wall time.
// Profile IDs match scripts/gameplay.py; no arbitrary multi-ID scheduling.
static unsigned gameplayProfile, gameTick, gaitFrame;
static float gaitPhase, stepRate, footSpeed;
static f32 footFreq, footVol, metalVol;
static int rhythmStopped;

int ManagerGameplay(unsigned profile) {
    if (profile > 11) return -1;
    gameplayProfile = profile;
    return 0;
}

static int gameplayAllowed(unsigned id) {
    if (gameplayProfile <= 4)
        return (id >= 0x0800 && id <= 0x0809) || id == 0x080F;
    switch (gameplayProfile) {
        case 5: return id == 0x2803;
        case 6: case 7: return id == 0x2804;
        case 8: return id == 0x2842;
        case 9: case 10: return id == 0x2843;
        case 11: return id == 0x3800;
    }
    return 0;
}

// Link: phase thresholds 10 and 24 in a 29-frame cycle, at the
// native phase rate for normal boots and the selected constant speed.
// Dodongo: 40-frame loop, transition across frame 21 or the wrap.
static int phaseStep(void) {
    float before = gaitPhase;
    gaitPhase += stepRate;
    if (gaitPhase >= (gameplayProfile == 11 ? 40.0f : 29.0f)) {
        gaitPhase -= gameplayProfile == 11 ? 40.0f : 29.0f;
        if (gameplayProfile == 11) return 1;
    }
    if (gameplayProfile == 11) return before < 21.0f && gaitPhase >= 21.0f;
    return (before < 10.0f && before + stepRate >= 10.0f) ||
           (before < 24.0f && before + stepRate >= 24.0f);
}

static int gameplayNext(void) {
    if (gameplayProfile <= 4 || gameplayProfile == 11) return phaseStep();
    // Mounted adult walk: speed 3, 0.75 coefficient, >0 and >16
    // animation frame thresholds, 35-frame play-once animation.
    // Young walk: speed 2, 0.75 coefficient, >1 and >19.
    // Count the update that observes endFrame before resetting.
    static const unsigned cycle[] = {17, 18, 11, 24, 15, 14};
    static const unsigned second[] = {7, 0, 0, 12, 0, 0};
    unsigned i = gameplayProfile - 5;
    gaitFrame = (gaitFrame + 1) % cycle[i];
    return gaitFrame == 0 || (second[i] && gaitFrame == second[i]);
}

static void gameplayInit(void) {
    if (gameplayProfile <= 4) {
        const int adult = gameplayProfile >= 3;
        const int run = (gameplayProfile % 2) == 0;
        footSpeed = run ? (adult ? 6.0f : 5.5f) : 2.0f;
        float above = footSpeed - 3.7f;
        float phaseRate = above >= 0.0f && (adult ? .6f : .8f) * above >= 1.0f
            ? 1.2f + (adult ? .35f : .4f) * above
            : (adult ? .55f : .5f) + (adult ? .27f : .4f) * footSpeed;
        stepRate = phaseRate * 1.5f;
    } else if (gameplayProfile == 11) {
        stepRate = 1.5f * .75f;
    } else {
        return;
    }
    // Begin at the first contact, without the walk-start animation.
    while (!phaseStep()) {}
}

static void gameplayPlay(u16 id, unsigned task) {
    if (gameplayProfile <= 4) {
        if (gameplayProfile >= 3) id += 0x80;
        // func_800F3F84 and func_800F4010, stationary representative speed.
        float scale = footSpeed / 6.0f;
        footVol = footSpeed > 6.0f ? 1.0f : scale * .22500002f + .775f;
        footFreq = footSpeed > 6.0f ? 1.1f : scale * .2f + .9f;
        Audio_PlaySfxGeneral(id, &gSfxDefaultPos, 4, &footFreq, &footVol, &gSfxDefaultReverb);
        if (!compactTrace)
            printf("event,%u,%u,%u,%u,%u\n", task, gameTick, (unsigned)id,
                   (unsigned)(footFreq * 1000), (unsigned)(footVol * 1000));
        if (footSpeed > 1.1f && (gAudioCtx.audioRandom % 2)) {
            u16 gear = id & 0x80 ? NA_SE_PL_METALEFFECT_ADULT : NA_SE_PL_METALEFFECT_KID;
            metalVol = (scale * .7f) + .3f;
            Audio_PlaySfxGeneral(gear, &gSfxDefaultPos, 4, &footFreq, &metalVol, &gSfxDefaultReverb);
            if (!compactTrace)
                printf("event,%u,%u,%u,%u,%u\n", task, gameTick, (unsigned)gear,
                       (unsigned)(footFreq * 1000), (unsigned)(metalVol * 1000));
        }
    } else {
        SFX_PLAY_CENTERED(id);
        if (!compactTrace) printf("event,%u,%u,%u,1000,1000\n", task, gameTick, (unsigned)id);
    }
}

static void gameplayStep(u16 id, unsigned task) {
    if (task < 4 || rhythmStopped) return;
    if (!gameplayAllowed(id)) abort();
    if (stopTask && task >= stopTask) {
        // Stop scheduling, but let existing short one-shots and reverb finish.
        rhythmStopped = 1;
        printf("stop,%u\n", task);
        return;
    }
    if (task == 4) {
        gameplayInit();
        gameplayPlay(id, task);
        return;
    }
    // Integer clock conversion prevents accumulation of per-event rounding.
    unsigned frames = gAudioCtx.audioBufferParameters.samplesPerFrameTarget;
    unsigned rate = gAudioCtx.audioBufferParameters.samplingFrequency;
    unsigned target = (unsigned)(((u64)(task - 4) * frames * 20u) / rate);
    while (gameTick < target) {
        ++gameTick;
        if (gameplayNext()) gameplayPlay(id, task);
    }
}
