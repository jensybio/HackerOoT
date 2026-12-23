# Prototype observations and regression tests

[Roadmap](roadmap.md) · [Original test notes](https://github.com/jensybio/HackerOoT/blob/hob-ifp-prototype-1.0/docs/hob/first-person-roadmap.md)

These reports concern the HoB prototype. Reproduce each case during the corresponding IFP port before assigning it to the standalone build.

## Open observations

| Observation | Evidence | Next test |
| --- | --- | --- |
| Persistent weird angles | Intermittent tilt in Sacred Forest Meadow and Forest Temple. Idle, damage and prior cutscenes are possible triggers. | Compare first visit and revisit. Record HeadRoll and final Roll before and after idle or knockback. A retained HeadRoll alone is inconclusive. |
| Dim HUD icons | Items remained usable after icons faded. Association with leaving water is uncertain. | Record HUD alpha and item usability before entering water, during ascent and on land. |
| Headless body while climbing | Some angles expose the body. Wider FOV may reveal more of it. | Repeat the same climb at 0/0 and 50/50. Record camera position and visibility state before changing the head guard. |
| Arm framing | The arm can appear long at wide aiming FOV. | Compare vanilla aim modifiers at 0/0 with 100/100. Check slingshot framing with native letterboxing. |

## Prototype fixes to preserve

- **Setting transitions** — Revisit boundaries 3 ↔ 62 and 62 ↔ 4. Check for a brief external view. Keep the visibility guard until its remaining responsibilities are understood.
- **Warp and movement** — Check orientation after a warp, door prompts, swimming ascent and Iron Boots. Test climbing limits in both directions.
- **Knockback** — Repeat the Moblin hit. Verify eye placement through launch, landing and head shake on recovery.
- **Weapon controls** — Compare ZR with the equipped D-pad button immediately after Return and while walking. Return leaves the weapon in hand. Put Away stows it. ZR alone should never equip another item.
- **Boomerang** — The prototype deliberately shows the body during preparation and returns to first person on release. The locked edition still needs a first-person solution. Evaluate flight tracking separately.

## Reporting

Record branch, commit, scene, age, equipment, settings, steps, expected result and actual result. Attach a short diagnostic recording when the failure lasts only a few frames.
