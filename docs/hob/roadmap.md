# Hero of Blocks roadmap

25 December 2026 · `hero-of-blocks`

This is the shared record for HoB development sessions. Add new playtest findings under **Ideas & Observations** with the date, setup, input, visible result and open question. Move an idea into a milestone when its scope is agreed. Keep the original test case for regression testing.

## Next room — Ice Path

Start a Blender greybox with Verticality 0.4. Build an entrance, exit, walls, slippery lanes, rough stops, blocks and switches. Try a tall, unclimbable block where it changes access. Test a complete route in third and first person before detailing ice, water and fog.

Record which moves depend on reaching a particular side of a block. Replay with each recovery tool. Use those results to decide which physics changes the next rooms need.

## Completed QoL round

QoL and Verticality use independent version numbers.

| Version | Playtested change | Preserve in future work |
| --- | --- | --- |
| 0.1 | A reveals the current text page, including dialogue that blocks B skip. | A subsequent press advances. Preserve B skip and use `Message_GetAdvanceButtons()` for mapping. |
| 0.2 | Pause transitions matched Majora’s Mask by eye. | Preserve full camera travel, both halves of the Z/R animation, panel movement and final opacity. Leave cursor repeat and item equip timing unchanged for now. |
| 0.2.5 | Modern uses L/R for pages and Z for debug. Vanilla and Classic retain Z/R and L. | Keep `HOB_CONTROLLER_VANILLA`, `HOB_CONTROLLER_CLASSIC` and `HOB_CONTROLLER_MODERN` independent of D-pad item support. Classic might gain D-pad items. Keep experimental labels in the debug UI. |
| 0.3 | Room Reset uses a stationary vortex at Link’s cast position. | Preserve the vanilla skeletal effect, size and growth rate without warp or block scaling. Skip sustain. Overlap growth with a 30-frame fade ending with recovery. Fade casting wind separately. Keep the block sound and start block motion after the locked cast. |
| 0.3.1 | [Cast from Movement](https://github.com/jensybio/HackerOoT/commit/9f98ce72844fb8c4f0a6c89e4bb1b3e531a21012) stops Link on a valid grounded press. | Recheck running, braking, strafing and holding the stick through recovery in both views. Keep airborne, carrying, pushing, damage and Link Warp exclusions. |

## Verticality after 0.4 Stack Momentum

Two earlier proposals remain open. The combined plan originally left momentum unscheduled. Keep it visible until the order is decided.

| Stage | Separate milestones | Combined proposal |
| --- | --- | --- |
| 0.5 | Universal Gravity for unsupported blocks, including resting and reset states | Universal Gravity and Accordion Stack Reset |
| 0.6 | Accordion Stack Reset, unfolding stacks during reset | Link Displacement and Crushing |
| 0.7 | Link Momentum and Catapult | Candidate slot for Link Momentum and Catapult |
| 1.0 | Stabilize physics | Stabilize physics |

Retain displacement and crushing under either plan. Improved Undo supplies test cases across milestones. Impact and Brittle remain deferred.

## Ideas & Observations

### 25 December 2026 — Smart HUD and widescreen

Use the Start button during pause opening and closing as the first visual reference. The vanilla fade mechanism already feels at home in OoT. The current HoB timing reflects the faster menu introduced in QoL 0.2.

In [z_kaleido_scope.c](../../src/overlays/misc/ovl_kaleido_scope/z_kaleido_scope.c), ordinary pause opening and closing change `interfaceCtx->startAlpha` by `255 / PAUSE_MENU_ANIM_NSTEPS` per update and set the endpoints explicitly. HoB currently uses 8 page-switch steps and 4 opening/closing steps. Integer division gives 63 per step, so keep the final assignment to 255 or 0.

| Transition | Candidate behavior | What to check |
| --- | --- | --- |
| Visible ↔ hidden | Try the Start fade duration between full opacity and zero. | Keep contextual A prompts readable when an action becomes available. |
| Enabled ↔ disabled | Compare vanilla’s immediate change with a short fade to the existing dimmed opacity and back. | Change input availability immediately. Animate only the icon. Reverse from the current opacity if status changes mid-fade. |

Both are experiments. Test a disabled item while hiding and restoring the HUD. Keep the existing first-person report of usable but dim icons separate from intentional fading.

- Check existing 16:9 support, targeting and framing before moving HUD elements toward the edges.
- Try roughly half-size HUD elements on a large display and check handheld readability. Compare the familiar N64 layout with optional Modern controller hints.
- Preserve OoT’s visual identity. Use playtests to decide whether each change makes interaction easier.

### 25 December 2026 — Camera and D-pad hints

Try the pause menu’s Z/R arrow style in four directions while L enables free rotation in Captain Toad mode. Keep ordinary gameplay clear. Explore the same visual language for D-pad hints. Preserve horizontal pan, zoom and existing collision behavior. Vertical pan remains a separate Camera Mode idea.

### 25 December 2026 — Pit, stack and alternate solutions

Place one tall block and two stacked normal blocks beside a pit. Compare drop counts, order and resulting stacks unaided, with Undo, with Room Reset and with Farore’s Nut. Selective reset allowed arrangements that ordinary pushes could not reach.

For each room, decide whether the challenge is strict Sokoban positioning, open experimentation or a mixture. Keep creative solutions that preserve the core challenge. If reaching a specific side is essential, try a room-specific restriction on individual resets before considering a global one. Record any new rules for future Zoraban Lab solver work.

| Tool | Question for the room designer |
| --- | --- |
| Undo | Which consequences of the last move should reverse together? |
| Farore’s Nut | Can resetting one block bypass the required approach? |
| Room Reset | What advantage does Link gain by keeping his position? |
| Link Warp | Can teleportation bypass the room’s layout? |
| Retry | Would restoring Link’s starting position, stacks, switches and doors recover a failed attempt that Room Reset cannot? |

### 25 December 2026 — Riding a block during Undo

Stand on the block and undo an upward displacement. Link traveled upward with his feet partly inside it. During horizontal movement the block moved out from under him. Repeat both cases near a wall, under a low ceiling and at an edge. Decide separately how to carry Link, handle crushing and transfer velocity when support ends.

The earlier moving vortex followed a block, then coasted after despawn and slowed by the same increments used for block acceleration. Revisit this for individual resets, accordion resets or other moving effects. Keep the Room Reset vortex stationary.

### 25 December 2026 — Other threads

- **Mirror Mode** could add replay value. Check directional puzzles and camera controls.
- **Din’s Nut** is a candidate for a C learning session. Effect and puzzle rules remain open.
- **Community fixes** deserve a source and license check before reuse. Compare BetterOoT Quick Text with single-page reveal before assuming equivalent behavior.
- **First person** retains R3 switching and puzzle integration in HoB. See the [first-person roadmap](first-person-roadmap.md) for aiming, targeting and camera handoff. [In First Person](https://github.com/jensybio/HackerOoT/tree/in-first-person/docs/ifp) has its own 0.2 controller mapping work.
- **Dialogue Editor** has separate work on rendering accuracy, metadata and collections. See the [editor notes](../../tools/dialogue-editor/README.md).
