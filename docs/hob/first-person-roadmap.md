# Hero of Blocks – First-person gameplay

## 3.3.19 — pending Ares verification

- Draw bow, slingshot, hookshot and longshot with a short D-pad tap. Expect Return, aiming FOV and letterbox. Cancel a held shot with A or B. Releasing afterwards should spend no ammunition and fire no projectile.
- After Return, expect gameplay FOV, no aim bars and the item still in hand. Press ZR or the same D-pad button to aim and fire again. Test an immediate re-press during lowering. At rest away from interactions, A should put the weapon away. Test B and door prompts in the carried state.
- Test boomerang cancellation before release, normal flight, catch and ZR rethrow. Check empty ammo, magic arrows, switching items and hookshot flight.
- Repeat the two Moblin hits. Check camera mode 6, function 19, stable Ready and HeadMode 3 during launch, landing and recovery if calibrated. Inspect the handoff and any body clipping. Compare sword swings and ordinary third-person damage.

## 3.3.18 — playtest passed

Reported working in Ares. Keep these cases for regression testing.

- **Camera reinitialization** — Walk both ways across dungeon setting boundaries 3 ↔ 62 and 62 ↔ 4. In established 1P, expect Timer 0, no sudden view of the body and no interruption of aim. Verify normal camera entry with R3, scene loads and cutscene exits. ViewReady still gates head hiding, weapon placement and FOV.
- **ZR fire** — In Experimental B, draw with the assigned D-pad button, then use Z on controller 2. Test bow, slingshot, hookshot, longshot and boomerang. Check press, hold, release, swapping fingers while held, A/B cancel, empty ammo and changing items. ZR alone should never equip an item.
- **Parallel movement** — Check surface swim, steerable dive and ascent, equipping/removing Iron Boots mid-water, walking backwards on the bottom, ordinary airborne steering, shield movement and mobile spin charge. Verify ledge grabs, landing, knockback and manual targeting retain native control. Parallel affects facing during steering. It does not add movement to forced animations, horse riding, climbing or aiming.
- **Pose diagnostics** — In First Person Mode Settings enable Camera Diagnostics. Record HeadMode, SampleMode, Calibrated, HeadRoll, Offset and Roll before and after the trigger. HeadMode 0 is normal, 1 samples neutral pose, 2 idle fidget, 3 animation ownership and 4 pose handoff. A retained HeadRoll alone does not establish a tilted camera.

## Known errors

| Issue | Evidence | Next check |
| --- | --- | --- |
| Persistent Weird Angles | Intermittent in Sacred Forest Meadow and Forest Temple. Knockback, idle and prior cutscene are possible triggers. | Compare first visit with Sheik and revisit. Test Natural Head Roll 0 then 100, R3 and scene reload. |
| Persistent Disabled HUD | Dim icons can remain usable. Water association unconfirmed. | Compare HUD alpha, item status and environment on exit from water. |
| Headless Link | Knockback and climbing can expose the body. Underwater parallel movement passed. | Retest knockback in 3.3.19. Compare climbing at 0/0 and 50/50 FOV. |

## Later work

- Separate camera ownership, rendering and movement decisions after regression tests.
- Prototype full movement while aiming independently of the ZR input change.
- Evaluate first-person targeting and boomerang follow camera individually.
- Verify debug cutscene skip, including event flags and rewards. Explore cutscenes from Link’s perspective as a separate experiment.
