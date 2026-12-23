# Dialogue Editor 0.2

Run from the root of your Hero of Blocks checkout with Python 3.

```sh
python3 tools/dialogue-editor/start.py
```

The launcher opens the browser and prints a local URL. Only the editor and
`assets/text/message_data.h` are served, on loopback. Keep the terminal open
and press Ctrl+C when finished. Opening the HTML directly will not load data.

## Edit a message

- Choose an ID. The dropdown lists custom definitions in file order. It skips
  title-card examples 0x8000/0x9000 and reserved 0xFFFC/0xFFFD.
- Use the numbered tabs for BOX_BREAK pages. TEXTID links within the same
  hexadecimal block of 16 IDs get message tabs in source order.
- Select text and click a colour. Enter adds a line break. Existing sound cues
  can be exchanged or removed. Preview metrics are approximate. No audio plays.
- A dot marks changes. Undo and reset apply to the selected message across
  all pages. All changes remain in memory until reload or close.
- **Kopier kode** copies the entire selected definition. **Vis kjeden** lets
  you copy a linked group if only whitespace separates its definitions.
  Replace just the matching source in your local header. Check
  `git --no-pager diff -- assets/text/message_data.h` before building.

## Scope

The parser targets the second MSG slot in the project's four-slot definitions.
It retains the original source and patches individual string literals or a
sound cue. Unknown message controls make a definition read-only. This is a
source editor, not a C preprocessor. Check the preview against the game.
No files are written. Reload to read external updates after copying your edits.

## Ideas

Add blank messages, show occupied and available IDs, and support moving,
renaming and renumbering IDs with reference checks. Keep optional metadata in
C comments. Explore colour convention hints on hover, custom colours with
engine support, accurate glyph widths, timing and reviewed file saving.
