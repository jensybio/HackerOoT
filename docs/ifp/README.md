# Ocarina of Time — In First Person

**0.1 · Project Foundation** — The current build plays like unmodified HackerOoT. The working first-person prototype lives in [Hero of Blocks 3.3.20](https://github.com/jensybio/HackerOoT/tree/hob-ifp-prototype-1.0) at `8a450c506`. Start with [0.2 Controller Mapping](roadmap.md).

## Goal

Play the original campaign from the opening through the ending through Link’s eyes. Keep the camera in first person during combat, traversal, interactions and scripted scenes. Preserve progression, controls that players already know and normal save files across compatible test builds.

## Integration contract

- Plan a single build setting, `IFP_LOCK_FIRST_PERSON`. Set it to 1 by default for the standalone edition. At 0, allow R3 switching in projects such as HoB. Check startup, mode changes and camera handoffs independently.
- Use IFP names for shared code. Keep Zoraban, keychain unlocks and custom item rules in the host project.
- Separate camera placement, player rendering and movement. A change of camera setting alone should never decide whether to hide the head.
- Review each prototype change against `main`. Port the smallest behaviour we can explain and test. Preserve project conventions and record why any exception is necessary.
- Send generally useful tooling and behaviour-preserving cleanup to `foundation`. Reconcile the original HoB implementation before merging the standalone system back.

## Start here

- [Milestones and acceptance tests](roadmap.md)
- [Prototype observations and regression tests](known-issues.md)
- [First session and handoff](development-log/2026-12-23-project-foundation.md)
- [Development environment](../foundation/README.md)
