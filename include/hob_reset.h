#ifndef HOB_RESET_H
#define HOB_RESET_H

#include "z_math.h"

struct PlayState;

#define HOB_RESET_SINK_FRAMES 17
#define HOB_RESET_SINK_DEPTH 140.0f
#define HOB_RESET_RISE_FRAMES 60
#define HOB_RESET_RISE_SPEED 1.0f
#define HOB_RESET_TOTAL_FRAMES (HOB_RESET_SINK_FRAMES + HOB_RESET_RISE_FRAMES)

#define HOB_RESET_ORB_Y_OFFSET 120.0f
#define HOB_RESET_ORB_SCALE 0.025f
#define HOB_RESET_ORB_FLASH_FRAMES 9.0f

#define HOB_RESET_CYLINDER_GROW_FRAMES 30
#define HOB_RESET_CYLINDER_FADE_FRAMES 30
#define HOB_RESET_CYLINDER_DECELERATION 0.5f

#define HOB_RESET_COATING_GROW_FRAMES 17
#define HOB_RESET_COATING_FADE_FRAMES 30
#define HOB_RESET_COATING_ALPHA 180

void HobReset_DrawOrb(struct PlayState* play, Vec3f* pos, f32 scale, s32 alpha);
void HobLinkWarp_SetFade(s32 alpha);
void HobRoomReset_Request(struct PlayState* play);
s32 HobRoomReset_IsRequested(struct PlayState* play);

#endif
