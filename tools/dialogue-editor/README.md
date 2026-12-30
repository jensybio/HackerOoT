# Dialogue Editor 0.8 — Workspace

Run from the root of your Hero of Blocks checkout with Python 3.

```sh
python3 tools/dialogue-editor/start.py
```

The launcher opens the browser and prints a local URL. The loopback server
serves the editor, message header, two texture segments and a local catalogue
of sound IDs and colour examples. The launcher prepares Z64 Audio Engine
with its existing playback target; SFX Lab and its full source scan are
not required. If the engine cannot build or initialize, the editor still
opens with raw preview available where a mapped local WAV exists.
Keep the terminal open and press Ctrl+C when finished.
Opening the HTML directly will not load data. Use --raw-only to skip
engine preparation, --no-build with already prepared engine objects,
or --no-browser to open the printed URL yourself.

## Workspace

The desktop editor occupies the browser viewport rather than scrolling the
whole page. The top row contains the message library, a numbered page rail
and a 4:3 monitor. The bottom row is a full-width work area with Text, Audio
and Code tabs. Change modes without losing edits or changing the active page.
Audio and box type/position still apply to the entire message, not one page.

- Search the library by ID or message text. Range and Hide vanilla keep the
  existing allocation rules. Rows display the first page, page count and a
  dirty mark. Filtering does not select a different draft.
- Use the page rail to select a BOX_BREAK page; the plus/minus controls remain
  accessible at the bottom of the rail. One-page messages have a dimmed rail,
  with Add page still available. Linked TEXTID navigation remains in the
  message panel.
- Drag the horizontal divider to prioritize either the monitor or work area.
  Keyboard: Up/Down (Shift for a bigger step), Home/End. Double-click the
  divider to restore its default. The preferred split is saved in local
  browser storage where available. The launcher defaults to loopback port
  38471 for a stable origin across sessions. If occupied, it chooses a free
  temporary port; use `--port N` to choose another stable origin or `--port 0`
  for a temporary one. Preferences are per browser origin.
- The monitor, message library and entire work area have maximize buttons
  and support double-clicking their headers. Click again or press Escape to
  restore. Reset Workspace restores the default split and layout only.
- Fit is the default monitor zoom; explicit 1×–4× is capped at the space
  available so the full image always stays visible. Preview settings (image,
  letterbox and variable position) are in the monitor settings dialog.
- The library, page rail and work views scroll independently. Save/Save all,
  Undo and Restore original retain their existing message semantics. Leaving
  the Audio view or hiding the work area cancels audition playback.

## Authoring controls

- **Boks** and **Posisjon i kode** edit the message header across every page.
  Placement simulation, 0/26/27/32 px letterbox bars, zoom and
  background images affect the preview only. Images stay in the browser.
  **Stretch to 4:3** restores stretched screenshots; **Cover** centre-crops
  and **Contain** adds black margins.
- Click a symbol to insert its source spelling, such as `[C-Right]`.
  Keep the brackets intact when editing. The counter, colour selection and
  renderer treat the whole sequence as one character. Accents use the NTSC
  charmap. With automatic colour enabled the palette applies the most common
  local English colour per button, falling back to A blue, B adjustable,
  C yellow and others default. You can override it with a colour button.
- Hover over colours for hints and frequent short text samples. The server
  estimates usage from the English MSG slots of
  `extracted/ntsc-1.0/text/message_data.h` when available. These are examples,
  not rules. Without the extracted header only general hints are available.
- Search the SFX tables by one or more fragments, e.g. `VO ZORABAN`.
  Select a result to set the cue, or **Ingen lyd** to remove it. New cues
  precede the first English literal. Existing cues retain their position.
  One SFX per message is supported. Use **▶ Spill av** for the selected
  preview mode. Press **■ Stopp** to cut playback; changing the message,
  cue or acoustic controls also stops the preview.

## Sound preview

**Mixed SFX** is the default when Z64 Audio Engine is available. The
local service streams native stereo signed 16-bit PCM directly to Web
Audio using the same engine as SFX Lab. All 1,153 catalogued IDs are
addressable, including synthetic waveforms, layered effects and five
known silent routes. Exact hexadecimal IDs and symbolic names resolve
to the same canonical ID without modifying the saved cue. Each playback
chooses a fresh 32-bit seed for authentic isolated random variations.

Choose Audio Spec (0 by default) and Room Echo (0–127, default 0)
to audition the acoustics. These controls affect preview only, not the
message, ROM or scene settings. Centered playback is an isolated
sound test rather than a simulation of a room's positional audio.
Natural sounds finish normally; sustained sounds continue until manually
stopped or the preview is changed/closed. Stop cuts the audio and
cancels the worker. No rendered WAV library is created.

**Raw Sample** retains the original preview mapping. The server reads
sequence 0, soundfonts and sample banks and looks for local WAVs in the
project or extracted NTSC 1.0 assets. This plays a single raw recording
at its original speed, without mixing, pitch or envelope instructions.
If a mixed ID is unavailable but a raw mapping exists, the editor
explicitly uses the raw sample. If the engine fails during playback, select
Raw Sample to try a mapped file. Unavailable audio never blocks changing
or saving the original SFX cue. Restart after changing local audio assets.

Try the Zoraban Girl greeting, a layered effect, or a sustained effect.
Select another preset or room echo and listen again. The native engine
logs the available number of mixed and raw previews at launch.

## NTSC 1.0 preview

The 320 × 240 canvas reads `nes_font_static` and `message_static` from
`extracted/ntsc-1.0/baserom/` after local asset extraction. No ROM data is
bundled. Check the status under the preview. Missing resources use a browser
font or a solid background with the same layout coordinates.

The status shows byte counts or read errors. Each complete 128-byte glyph
can render independently. The NTSC 1.0 texture XML defines 139 glyphs through
0xAA. The charmap also assigns 0xAB to `[D-Pad]`. Without its texture the
preview uses ◇ and warns. The C spelling is preserved. The editor does not
add support for this symbol to the game.

Use Fit or 1×–4× (capped to fit the panel). Variable positions default
to the lower box. Choosing another position only changes the preview.

The renderer targets NTSC English. Wooden and ocarina shading is approximate.
The ocarina preview omits the clef and notes.
Widths, RGB values, 75% scale, 12 px line spacing and box coordinates follow
`src/code/z_message.c` and `src/code/z_construct.c`. Test with 0x7505, box 3.
With the bottom placement, the text starts at y=158. Remove the trailing
newline and it starts at y=162. Undo restores the original.

Filtering, blending and the static end icon are approximations. The input
caps each page at 200 characters. For supported ASCII messages the editor
also warns about the 200-byte decoded buffer including controls and the
120 glyph slots excluding spaces and newlines. Warnings do not block copying.

## Edit a message

- Choose a range and ID. Empty opens a blank draft. Drafts survive switching
  ranges but disappear on reload. Save or copy the generated code before closing.
  The launcher indexes IDs in extracted/ntsc-1.0/text/message_data.h.
  Vanilla entries are disabled and can be hidden. Missing index disables new IDs and saving.
- All Custom Messages includes edited drafts. The dropdown lists custom definitions in file order. It skips
  title-card examples 0x8000/0x9000 and reserved 0xFFFC/0xFFFD.
- **Legg til side** inserts a page after the current one. **Fjern side**
  removes the current page unless it is the only one. Undo restores the
  previous page and content. Message SFX and trailing TEXTID are retained.
- IDs 0x0100–0x01FF show a reminder about Navi's automatic voice cue.
  An extra SFX remains optional. No default SFX is inserted.
- Use the numbered tabs for BOX_BREAK pages. TEXTID links within the same
  hexadecimal block of 16 IDs get message tabs in source order.
- Select text and click a colour. Enter adds a line break. Sound cues can be added, changed or removed. Preview metrics are approximate.
- A dot marks changes. Undo and reset apply to the selected message across
  all pages. Reset restores the most recently saved version.
- **Kopier kode** copies the entire selected definition. **Vis kjeden** lets
  you copy a linked group if only whitespace separates its definitions.
  Check
  `git --no-pager diff -- assets/text/message_data.h` before building.

## Import one message

Choose **Lim inn kode** and paste a complete DEFINE_MESSAGE with four MSG
slots. Only the second slot can contain dialogue. If IDs differ, choose
the selected editor ID or the pasted ID. Only the definition ID changes.
TEXTID references remain intact. New destinations require an available
vanilla index and a free ID in a configured range.

**Importer** updates the local draft and preview. Confirm before replacing
unsaved edits. **Angre** restores the previous draft for the destination.
The editor checks supported message syntax, not whether every SFX name
or linked message exists in your build. Import alone leaves the file untouched.

## Saving

Restart start.py after upgrading. **Lagre** (Cmd+S or Ctrl+S) writes the
selected message. **Lagre alle** writes all changed messages together.
Empty pages and invalid definitions block the entire batch. Untouched
blank slots are ignored. The editor asks before leaving with unsaved edits
when the browser permits it.

The local server validates IDs against the extracted NTSC 1.0 header and
replaces assets/text/message_data.h atomically. Save pending VS Code edits
before opening the editor. If the file on disk has changed, copy your
unsaved definitions, reload and reconcile them with the updated file.
A successful save makes no Git commit.

Run the file handling and audio bridge tests from the project root with
`python3 -m unittest discover -s tools/dialogue-editor`.

With the engine prepared and local assets available, set Z64_TEST_NATIVE=1
for extra native PCM parity and cancellation tests. Optional client smoke
test: node tools/dialogue-editor/test_audio_preview.js.

## Scope

The parser targets the second MSG slot in the project's four-slot definitions.
It retains the original source and patches selected header fields, string literals and the
sound cue. Unknown message controls make a definition read-only. This is a
source editor, not a C preprocessor. Check the preview against the game.
Reload to read external updates after copying your edits.

## Ideas

Support moving,
renaming and renumbering IDs with reference checks. Keep optional metadata in
C comments. Explore item icons, custom symbols and colours with
engine support, timing.
