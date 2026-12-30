# Changelog

## 0.8 — 2026-12-30 — Workspace

- Replace page scrolling with a message library, numbered page rail, fixed-aspect monitor and full-width Text/Audio/Code workspace.
- Add message search, draggable/keyboard-adjustable row split, panel maximization and Reset Workspace.
- Remember the preferred row split per browser origin; launch on a stable loopback port with collision fallback.
- Keep existing message storage, parser, native audio bridge, preview and Undo semantics.

## 0.5 — 2026-12-23

- Preview one local WAV for the selected SFX when a mapping is available.
- Stop playback on cue changes and discard stale audio requests.

## 0.4.1 — 2026-12-23

- Accept the 139-glyph NTSC font and fall back per missing glyph.
- Report resource sizes, read failures and missing D-pad artwork.
- Default to vertical editing and 4:3 stretch, with cover and contain options.

## 0.4 — 2026-12-23

- Add side-by-side editing, local backgrounds and letterbox presets.
- Edit textbox type and position, and search the local sound tables.
- Insert button symbols and accents with optional automatic button colours.
- Derive colour examples and button preferences from local English text.

## 0.3 — 2026-12-23

- Render English black and blue boxes on a 320 × 240 canvas with local I4 textures.
- Apply game advances, colours, shadows, placement and line offsets.
- Add zoom, a fallback status, a 200-character cap and buffer warnings.

## 0.2 — 2026-12-23

- Load custom messages from the checkout using a local Python launcher.
- Browse IDs, BOX_BREAK pages and linked TEXTID groups.
- Preserve source formatting when copying edits.

## 0.1 — 2026-12-23

- Added a standalone dialogue prototype with four linked Zoraban Girl messages.
- Preview text, manual line breaks and colours while editing.
- Select a voice cue, undo changes and restore individual examples.
- Copy one or all four C definitions with the original message links.
