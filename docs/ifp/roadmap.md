# IFP roadmap

[Project overview](README.md) · [Test notes](known-issues.md)

Only 0.1 is complete. Each later milestone needs a reviewed diff, a build and recorded playtest results. Keep input changes separate from camera changes so failures can be reproduced.

| Stage | Work | Acceptance check |
| --- | --- | --- |
| ✅ 0.1 Project Foundation | Set up worktrees, shared documentation and editor configuration. | Build and launch both HoB and baseline IFP in ares. Preserve the prototype tag. |
| 0.2 Controller Mapping | Trace native C buttons and D-pad slots. Document both ports before changing inputs. | Test each slot, Navi, menus and ocarina. Record conflicts and compare with vanilla. |
| 0.3 Dual-stick Input | Read port 2 analog input and button edges separately from port 1. | Move and look simultaneously. Check neutral drift, held buttons and disconnected port 2. |
| 0.4 First Person Camera | Establish eye position, yaw, pitch, L recenter and the perspective lock. | Verify spawn, warp and setting transitions. R3 switches only in flexible builds. |
| 0.5 Body Rendering | Coordinate head visibility and body rendering with the active camera. | Test child and adult at walls, slopes and camera handoffs. Check for head flashes and headless views. |
| 0.6 Parallel Movement | Keep facing aligned with intended view during controllable movement. | Walk, strafe and reverse while turning. Test ledges, prompts and interaction reach. |
| 0.7 Animated Camera | Calibrate neutral pose and apply configurable head motion. | Compare idle, damage and recovery at minimum and maximum motion. Verify roll returns to neutral. |
| 0.8 Special Movement States | Cover climbing, swimming, diving and Iron Boots. | Check circular look limits up and down, ascent, underwater steering and transitions back to land. |
| 0.9 Ranged Weapons & FOV | Restore native aiming arms, letterboxing, Return, Put Away and ZR parity. | Compare bow, slingshot, hookshot, longshot and boomerang against the prototype. Check FOV limits and cancellation. |
| 0.10 Forced Perspectives | Review sword attacks, targeting, doors, cutscenes, riding, death and revival. | Record every forced camera transition. Verify view, control recovery, event flags and rewards. |
| 0.11 Configuration & Playtesting | Test locked and flexible builds separately. | Complete a campaign in locked mode. Save, rebuild, reload and continue at multiple checkpoints. Verify a non-debug build. |
| 1.0 Release & Documentation | Publish controls, compatibility notes and patch instructions. | Apply the release patch to a clean supported base, launch and verify the release checklist. |

## Optional experiments

Explore full movement while aiming, boomerang tracking, gyro input, widescreen and debug cutscene skipping separately. Check progression after skipped events. Keep custom projectile items in the host project.
