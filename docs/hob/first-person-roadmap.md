# Hero of Blocks – First-person gameplay

## First Person Prototype 1.0 — complete

The [prototype tag](https://github.com/jensybio/HackerOoT/tree/hob-ifp-prototype-1.0) preserves Gameplay 3.3.20 at `8a450c506`. On 22 December 2026 the developer built the new Hero of Blocks worktree, started in the Zoraban reception in ares and confirmed that ZR matched the assigned D-pad input when rearming a carried weapon. This closes the intermittent rearm report from 3.3.19. The detailed cases below remain a regression checklist.

HoB retains R3 perspective switching. The prototype combines right-stick look, parallel movement on land and underwater, animation-driven camera motion, climbing free look and ranged aiming. The tested FOV settings are 50/50 for gameplay and 0/0 aim modifiers for vanilla aiming. Keep the extra 60 units of interaction reach where applicable.

Foundation now supplies [shared setup and worktree documentation](../foundation/README.md) and the NTSC 1.0 US editor configuration. The [In First Person project](https://github.com/jensybio/HackerOoT/tree/in-first-person/docs/ifp) will isolate the reusable changes for the original campaign. Keep Zoraban and custom item integration here.

## 3.3.20 — ZR parity verified in ares

- Experimental B with 1P selected. Z on controller 2 mirrors the assigned D-pad button for the ranged weapon in hand. Native item handling decides whether the input can be used.
- Compare ZR and D-pad immediately after Return, during lowering and after a pause. Repeat standing, walking, strafing and changing direction. Test bow, slingshot, hookshot, longshot and boomerang.
- Hold both triggers and release one at a time. Expect one shot on the last release. Cancel with A/B, release, then press again. Verify ZR never equips a weapon or overrides an explicit slot change.
- If ZR still misses a press, capture the port 2 button events and the selected item slot alongside the player action. Full movement while aiming is a separate experiment.

## 3.3.19 — playtest notes

Return and ZR worked in first person. ZR intermittently failed to rearm from carry while moving or shortly after Return. Moblin knockback improved, including the head shake on recovery. Keep the following regression checks.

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
| Headless Link | Climbing can expose the body. Moblin knockback improved in 3.3.19. | Compare climbing at 0/0 and 50/50 FOV. Keep ViewReady until a specific regression is reproduced. |

## Forced perspectives — first-person coverage

- Working in playtests — ordinary movement, swimming, Iron Boots, ranged aiming and knockback.
- Recheck climbing with wider FOV. Compare sword attacks and Z-targeting with their existing cameras.
- Preview door-opening animations and selected cutscenes from Link’s perspective. Check camera handoff, visibility and framing before enabling individual cases.
- Explore horseback movement, death and revival later.

## Later work

- Track standalone campaign development on `in-first-person`. Verify normal saves across builds and document controls and patch distribution.

- Separate camera ownership, rendering and movement decisions after regression tests.
- Prototype full movement while aiming independently of the ZR input change.
- Evaluate first-person targeting and boomerang follow camera individually.
- Verify debug cutscene skip, including event flags and rewards. Explore cutscenes from Link’s perspective as a separate experiment.
