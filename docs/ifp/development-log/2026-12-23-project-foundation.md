# 2026-12-23 — Project Foundation

[Project overview](../README.md) · [Roadmap](../roadmap.md)

## Session goals

Preserve the playable HoB prototype and prepare a clean branch for a standalone first-person campaign.

## Implemented changes

Established [four worktrees](../../foundation/git/worktrees.md), separate build environments and a shared VS Code workspace. Foundation contributed macOS setup notes, NTSC 1.0 US IntelliSense and Git documentation. No gameplay code changed in IFP.

## Technical discoveries

The Mac cross-compiler lives under `$HOME/.local/mips-gcc/bin`. Check PATH after deactivating an older Python environment. The editor configuration and Make build options are independent.

## Design decisions

Keep main as the original reference. Use Foundation for shared improvements. Rebuild the first-person system feature by feature from the tagged prototype to avoid importing unrelated puzzle mechanics.

## C programming concepts

Distinguish preprocessing with `#if` from C control flow with `if`. During review, predict the responsible function, inspect surrounding code and explain each change before committing. Separate renaming from behaviour changes.

## Playtest results

On 22 December the developer built and launched both NTSC 1.0 US projects in ares. HoB opened in reception and ZR matched D-pad behaviour. IFP retained baseline HackerOoT gameplay. After archiving the previous setup, both incremental checks reported up-to-date ROMs. No clean rebuild was performed after the move.

## Known issues

Carry forward the [prototype test cases](../known-issues.md). Verify Fast64 paths when Blender is configured. Retain the previous local archive pending final checks.

## Next session

Start 0.2 from the IFP worktree. Compare input handling against main and the prototype tag. Trace one D-pad press from controller input to item selection before editing. Explain the original C expression, propose the smallest change and agree on a test.
