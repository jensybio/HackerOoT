#ifndef HOB_DEBUG_H
#define HOB_DEBUG_H

#include "libu64/gfxprint.h"
#include "libu64/pad.h"

typedef enum {
    HOB_DEBUG_NONE,
    HOB_DEBUG_MENU,
    HOB_DEBUG_FREE_FLIGHT,
    HOB_DEBUG_ANIMATION,
    HOB_DEBUG_MUSIC,

    // NEW
    HOB_DEBUG_CONTROLLER_SCHEME,
    HOB_DEBUG_LOCOMOTION_LAB,
    HOB_DEBUG_TOAD_CAMERA,
    HOB_DEBUG_BLOCK_PHYSICS,
    HOB_DEBUG_SFX
    // END NEW
} HobDebugMode;

typedef enum {
    HOB_RESET_ORIGINAL,
    HOB_RESET_CYLINDER,
    HOB_RESET_COATING,
    HOB_RESET_ORB,
    HOB_RESET_ORB_VORTEX,
    HOB_RESET_ORB_COATING,
    HOB_RESET_AESTHETICS_COUNT
} HobResetAesthetics;

// NEW
typedef enum {
    HOB_CONTROLLER_VANILLA,
    HOB_CONTROLLER_CLASSIC,
    HOB_CONTROLLER_MODERN,
    HOB_CONTROLLER_SCHEME_COUNT
} HobControllerScheme;

typedef enum {
    HOB_ANALOG_RESPONSE_OOT_NATIVE,
    HOB_ANALOG_RESPONSE_QUADRATIC
} HobAnalogResponse;

typedef enum {
    HOB_LOCOMOTION_FREE_STRAFE,
    HOB_LOCOMOTION_STEERING,
    HOB_LOCOMOTION_COUNT
} HobLocomotionScheme;
// END NEW

extern HobDebugMode gHobDebugMode;
extern f32 gHobBlockAcceleration;
extern HobResetAesthetics gHobResetAesthetics;

// NEW
extern HobControllerScheme gHobControllerScheme;
extern HobAnalogResponse gHobAnalogResponse;
extern HobLocomotionScheme gHobLocomotionScheme;
extern s32 gHobLocomotionBody;
extern s32 gHobLocomotionFootsteps;
extern s32 gHobLocomotionHeadBob; // percentage, 0-100
extern s32 gHobWalkingHeadBob; // percentage of general position bob during grounded movement
extern s32 gHobLocomotionHeadLook; // percentage, 0-100
extern s32 gHobLocomotionHeadRoll; // percentage, 0-100; gameplay only

// NEW: gameplay-based perspective experiment, independent of unk_6AD.
extern s32 gHobGameplayPerspective;
extern s32 gHobAutoZStrafe;
extern s32 gHobFirstPersonBodyVisible;
extern s32 gHobFirstPersonHeadVisible;
extern s32 gHobGameplayWalkingHeadBob;
extern s32 gHobFirstPersonRequested;
extern s32 gHobFirstPersonActive;
extern s32 gHobFirstPersonViewReady;
extern s32 gHobInteractionRangeBonus;
extern s16 gHobFirstPersonYaw;
extern s16 gHobFirstPersonPitch;
extern s32 gHobThirdPersonAutoCenter;

// Independent of the native camera's distance, pitch and mode timers.
typedef struct {
    s32 requested;
    s16 yaw;
    s16 pitch;
    s32 distance;
    s32 fov;
    s32 horizontal;
    s32 vertical;
    s32 collision;
    s32 fogReduction;
    s32 active;
    s32 panning;
    s32 beginBlend;
} HobToadCamera;

extern HobToadCamera gHobToadCamera;

// NEW: gameplay head sampling is independent of inspection calibration.
// Mode: 0 player look, 1 neutral calibration, 2 fidget, 3 action look,
// 4 first post-animation pose for the handoff.
extern s32 gHobGameplayHeadMode;
extern s32 gHobGameplayHeadCalibrated;
extern s32 gHobGameplayHeadSampleMode;
extern s16 gHobGameplayHeadYaw;
extern s16 gHobGameplayHeadPitch;
extern s16 gHobGameplayHeadRoll;
extern s16 gHobGameplayHeadRelativeYaw;
extern s16 gHobGameplayLookOffsetYaw;
extern s16 gHobGameplayLookOffsetPitch;
extern s16 gHobGameplayLookOffsetRoll;
// NEW: temporary offsets from the animated view, in binary angles.
#define HOB_CLIMB_YAW_MAX 19114        // 105 degrees
#define HOB_CLIMB_PITCH_FRONT 14564    // 80 degrees
#define HOB_CLIMB_YAW_SIDE 19114       // 105 degrees
#define HOB_CLIMB_PITCH_UP 0x4000      // 90 degrees (guarded when rendered)

typedef enum {
    HOB_CLIMB_DIR_NONE,
    HOB_CLIMB_DIR_UP,
    HOB_CLIMB_DIR_DOWN,
    HOB_CLIMB_DIR_LEFT,
    HOB_CLIMB_DIR_RIGHT
} HobClimbDirection;
extern s32 gHobClimbAutoCenter;
extern s32 gHobClimbQuickTurn;
extern s32 gHobClimbHeadBob;
extern s32 gHobClimbLookActive;
extern HobClimbDirection gHobClimbDirection;
extern s32 gHobClimbCenterReady;
extern s32 gHobClimbSwingTimer;
// Last camera sample, before and after the climb look offset and limits.
extern s16 gHobClimbAnimatedPitch;
extern s16 gHobClimbVisiblePitch;
extern s16 gHobClimbLookYaw;
extern s16 gHobClimbLookPitch;
// END NEW
// END NEW
// END NEW

// Camera-only head animation sample. Mode: 0 off, 1 neutral, 2 fidget.
extern s32 gHobHeadLookMode;
extern s32 gHobHeadLookCalibrated;
extern s16 gHobHeadLookTargetPitch;
extern s16 gHobHeadLookTargetYaw;
extern s16 gHobHeadLookPitch;
extern s16 gHobHeadLookYaw;
extern s32 gHobFpStrafeActive;
extern s32 gHobNeutralEyeValid;
extern f32 gHobNeutralEyeX;
extern f32 gHobNeutralEyeY;
extern f32 gHobNeutralEyeZ;
// END NEW

// NEW
s32 HobInput_IsModern(void);
u16 HobInput_PauseLeftButton(void);
u16 HobInput_PauseDebugButton(void);
s32 HobInput_UsesDpadItems(void);
u16 HobInput_RemapButtons(u16 buttons);
void HobInput_Remap(Input* input);
// END NEW

// NEW
u16 HobInput_GetGameplayPress(const Input* input);
u16 HobInput_GetCameraButtons(u16 buttons);
// END NEW

void HobRoomReset_NotifyAccepted(void);

void HobDebug_Draw(GfxPrint* printer);

u8 HobDebug_GetChannelMixVolume(s32 songIndex, s32 channelIndex);

#endif
