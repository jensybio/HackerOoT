# 3D Assets Lab 0.0.7.8.3 — Character Variants

Experimental, source-first asset inspection for Hero of Blocks (HackerOoT).
A local four-panel model viewer built on the verified 0.0.1 conversion pipeline.

## NPC Library

The NPC filter lists base skeletons, including shared bodies and animals.
Search by display name, original symbol or object package. Classification does
not imply complete outfits, faces or animation banks. Shared clips appear alongside local animations. Favorites remain keyed by package and symbol.

For Impa, check gImpaStartWhistlingAnim (40 frames) and gImpaWhistlingAnim
(55 frames). The adapter follows the 17 entries read by SkelAnime_GetFrameData
for this rig. No source assets or installed Fast64 files are modified.

## Character Variants

Open a shared Hylian or Kokiri body and use the double silhouette in Animation
Timeline. Character selects an En_Hy or En_Ko table entry. Several actors have
identical appearances. A new body/head combination converts once on demand.
The viewer keeps the current clip when the new rig has a matching action name.
Uncheck **Link Character Assets** to choose any head and body in that family.
Character then selects just the palette. Relinking restores the entire preset.

The color mixer uses the environment segments found in the imported material.
Reset colors restores the selected palette. Changes are temporary and affect
Textured and Unlit previews only. Eyes follow the head when it has an eye array.
Custom pairs can show seams. Tinting approximates the game's color combiner.
Actor movement, accessories and per-scene animation choices remain separate.

## Shared animation banks

Kokiri Boy and Girl, eight Hylian bodies and Cucco Lady use actor references
into object_os_anime. Duplicate actor slots share one imported action. Child
Zelda (ZL4) and Impa keep their local clips and append their own En_Viewer
clips from object_opening_demo1. Package indices for these shared banks
follow alphabetical symbol order. Actor numbers follow the C tables.
Missing references or incompatible channels can reduce the available count.
Bank clips preview skeletal motion only, without scene props or actor movement.

## Compatibility scanner

Stop the viewer and run one scanner at a time from the repo root. It uses
the viewer cache, local Blender worker and existing per-model timeouts.
No ROM or game source edits. Each completed check updates
`tools/3d-assets-lab/output/compatibility.json` atomically.

```sh
python3 tools/3d-assets-lab/scan.py --plan
python3 tools/3d-assets-lab/scan.py --skeletal --limit 10
python3 tools/3d-assets-lab/scan.py --category NPCs
python3 tools/3d-assets-lab/scan.py --match Zelda
python3 tools/3d-assets-lab/scan.py --static
```

Plan counts eligible and blocked models without running Blender. Static checks
use only approved roots. Match searches names, packages and symbols. Use
`--limit 185` for a larger batch. The default is ten new checks, including
validated cache hits. Repeat to continue. Ctrl+C leaves unfinished checks
pending. Unchanged failures are skipped unless you add `--retry`.
Changed fingerprints requeue automatically. Rebuild in the viewer to force
a new conversion of an existing preview, then scan again.

The report groups failures by stage and includes GLB counts, timings, cache
generation, warnings and errors. Selected covers the current filter. Total
includes earlier runs with other filters. A warning means the GLB passed
validation with caveats. Blocked means no supported job. Passed does not
verify visual fidelity. Exit 1 indicates failures in the selection.

## Launch the workspace

From the Hero of Blocks checkout, after the 0.0.1 backend setup:

```sh
python3 tools/3d-assets-lab/launch.py
```

The first launch downloads the pinned Three.js 0.180.0 tarball from the npm
registry, checks its SHA-512 integrity, and extracts only the required modules
and license under local `dependencies/`. No Node/npm installation, external
Blender application, CDN or browser extension is needed. Subsequent launches
use the verified local files; the Blender worker uses the existing local venv.
If the backend is absent, the workspace reports that setup is needed.

The three tools share `tools/tool_window.py`. Each requests a separate window
in supported default browsers on macOS and Windows/WSL. Safari may prompt for
Automation permission. Other browsers can choose a tab via the fallback.

The launcher opens a loopback-only server (default port 38473, falls back
to a free port if occupied; `--port N`, `--no-browser` available).
Keep the terminal open; Ctrl-C stops the server. A WebGL2-capable recent
browser is required. The server exposes only the workspace, its pinned
JS modules, local inventory metadata, status and the current generated model.

## Library

- **Models** opens first. Search by label, symbol, package or ID. All Types,
  Skeletal and Static combine with categories. Filters persist per browser origin.
  Click ☆ to save a model locally in this browser. The ★ next to search
  filters favorites alongside type, category and search. Toggle it off to
  restore all matches. Marking a favorite never starts conversion.
  Select a candidate for metadata. Double-click, press Enter on the row or use
  **Open** to request a preview. The left accent marks the displayed model.
  **Rebuild** forces a fresh conversion of the selected model. A failed
  conversion leaves the monitor, hierarchy and playback on the last good model.
- Generic imports target NTSC 1.0 Normal and Flex skeletons with Standard
  limbs and local C definitions. Eligibility is not a successful import.
  Curve, Skin and LOD remain browsable metadata.
  Known actor overlays help Fast64 find scales and texture arrays. Other
  skeletons use the default scale and may have missing dynamic textures.
- **Static · previewable** filters to five complete display lists with local C
  definitions. Plaque and Ice Cavern Block use actor scale presets (0.1).
  Deku Shield, Kokiri Sword and Small Key use the Get Item presentation scale
  (0.2). These are fixed presets. The Ice Cavern Block is the original pushable
  block, distinct from the generated Zoraban red ice. **Static** includes all
  other candidates for metadata inspection. No composite items yet.
  Static previews disable hierarchy and playback. Press **F** to frame the
  model at either scale. Changing the importer invalidates old previews once.
- Static previews inspect C sources and package-local display list .inc.c
  includes for texture names and WIDTH/HEIGHT references. Local definitions
  take precedence. ExternalFile entries in object XML disambiguate shared
  owners such as gameplay_keep. Missing numeric dimensions in texture loads
  are reported before Fast64 mesh import.
  Inspector lists shared textures and Objects → Related only shows their owners.
  Fast64 receives the array and dimensions in memory. XML supplies missing
  dimensions when available. Cache checks include the indexed C, header,
  XML and matching PNG files. Rescan after adding or renaming references.
  Ambiguous names, indirect macro aliases and arbitrary C expressions are
  outside this resolver's scope.
- Opening a standard skeleton checks all local standard C animations in
  its package against the limb count, data bounds and action range. Valid
  clips share one GLB. The animation arrows cycle through the dropdown in
  display order, wrapping at both ends. Switching preserves play/pause.
  Unambiguous literal AnimationInfo and AnimationHeader pointer tables in
  the assigned actor show zero-based C indices alongside names. Unnumbered clips retain
  their symbols. Child Zelda (zl4) slots 0 and 33 share one clip. Both
  entries select the same pose without simulating the transition. Failed
  imports are listed in Inspector. If none pass, the rest pose is shown.
  The first compatible clip wins in this order: catalog override, known
  actor start or unambiguous literal SkelAnime_Init / InitFlex pair, Idle,
  Stand, Wait, then source index order. Dynamic actor code is not evaluated.
  Shared packages can have unrelated rigs with equal limb counts. Structural
  compatibility does not guarantee artistic fit. Only explicitly configured external banks are included.
  Playback defaults to 20 samples/s without
  actor-specific multipliers, interpolation or scripted limb overrides.
- **Adult Zelda** uses the Hero of Blocks viewer tables in
  `ovl_En_Zl3/z_en_zl3.c`. Anime2 occupies slots 01–36 and Anime1 occupies
  37–62. The initial selection is 33 (Idle, `gZelda2Anime2Anim_009FBC`).
  Inspector shows the selected symbol, package, one-based indices, frame
  count and base playback rate. Missing or incompatible clips leave gaps.
  If the tables cannot be read, the dropdown omits game numbers and
  Inspector reports a warning. A missing bank does not block the other.
  Use Objects → Rescan after changing symbols or the order of the tables,
  then reopen the model. Both banks and the actor table file participate
  in cache validation.
- **Objects** highlights packages related to the selected model. Use **Related
  only** to isolate them, or search for an ID, package or resource symbol.
  Expand a package and a resource group to inspect individual declarations.
  **Rescan** refreshes metadata without conversion. **Save report** downloads
  the current index as asset-index.json, including missing-source diagnostics.
- The cache column uses ● for a stored preview, ○ for empty, ◌ during
  conversion, ◐ for stale and — for index-only rows. ⚠ indicates an asset
  issue or conversion failure. A verified post-export shutdown warning stays
  in Inspector and is counted separately as backend_warnings by scan.py.
  This release changes the importer fingerprint. Reopen models as needed.
  A stale cache needs a rebuild. No editing or game file writes are supported.
  Reserve * for unsaved changes and the pencil action for opening an editor.

Discovery reads include/tables/object_table.h, assets/xml/objects,
assets/objects and extracted/ntsc-1.0/assets/objects. It merges declarations by
package, resource group and symbol while retaining source paths. Additional
local directories can raise the package count above the registered count.
The scanner does not preprocess C, follow includes or validate importability.
It lists skeletons and candidate root display lists in packages without
skeletons. Some helper lists may appear. C texture identification, names,
categories and cross-package relationships are partial. Other is the fallback.
The Zelda and Link associations are explicit, not proof of clip compatibility.
The report may contain local paths and symbols. For a CLI-only scan without
Blender, run `python3 tools/3d-assets-lab/lab.py index` from the repo root.

## Preview

- Zoraban Girl is the configured reference asset. First launch builds
  it automatically in a background process if the cache is absent or stale.
- **Textured** opens automatically when a newly converted model has materials.
  **Unlit** bypasses studio lighting but preserves texture mapping, tint,
  alpha testing and view-dependent highlights. Solid and Wireframe are available for geometry inspection. Textured uses
  Fast64-decoded images and mesh UVs, with one base texture per material,
  basic tint and vertex color, and approximate filtering and lighting.
  The viewer reads per-material S/T tile settings from the build report
  alongside the GLB. It applies texture scale, shift and tile origin, clamps
  to the tile bounds and folds mirrored repeats per pixel. The standalone
  GLB retains simplified materials. The monitor derives generated coordinates
  from view-space vertex normals (regular and linear). Two single-intensity
  RGB patterns use the original primitive and environment colors, including
  primitive LOD fraction for gloss. For these patterns the GLB stores the
  untinted image. Inspector shows counts per translated material. Studio light
  approximates SHADE. Other combinations keep the basic preview path. N64 filtering, multi-texture combiners
  and texture animation remain approximate or unsupported.
- **Masked materials** counts GLB materials with alpha cutouts. **Masked textures**
  lists their images. Explicit alpha thresholds are preserved. For texture-edge
  coverage the adapter checks for binary image alpha used by the combiner.
  If render mode is inherited, mixed binary RGBA16 alpha with no forced blending
  can also trigger a mask. This approximation does not simulate translucency.
  Check Cucco's tail and comb, Bird's wings, Field Unused Fish's tail and
  Business Scrub's leaves in Textured and Unlit. Check Zoraban Girl for
  unintended holes. Rebuild stale previews before comparing.
- **Animation Timeline → Dynamic Textures** controls the displayed model.
  Switch views freely while playing. Textured and Unlit show the result.
  Auto · Blink uses an independent clock even while body playback is paused.
  Child and Adult Malon, Child and Adult Ruto, Impa, Nabooru and Zora
  support eye selection and blinking alongside the five existing profiles.
  Both Malons and Child Ruto have mouth selectors. Nabooru includes Wide
  eyes. Her open mouth is separate geometry. These seven use reviewed
  segment bindings with Fast64. For other skeletal NPCs the importer also
  tries a unique ActorProfile matching the object enum, skeleton reference
  and a face segment (08 or 09). Explicit mappings take priority.
  Timings approximate neutral actor
  behaviour. Auto follows selected En_Zl4 expressions (e.g. 28 Squint + Happy,
  11 and 13 opposite gazes) and En_Bom_Bowl_Man sleep and wake cues.
  Wake uses clip frames for seeking and fits two rapid blinks into the
  preview. These are curated defaults, not dialogue or cutscene simulation.
  Pick a fixed image to override blinking. Disable Link eyes to control
  each eye independently, including leaving just one eye on Auto. Relinking
  copies the first eye. Mouth choices are independent. Reset textures restores
  the current clip defaults. Manual choices persist until Auto, reset or model load. Hover for
  segment details. No game files are modified.
- **Hierarchy** shares the library panel. Select a joint to enable the overlay.
  Use the monitor header to switch between Skeleton off, Skeleton overlay and
  Skeleton only. Click a marker to reveal its tree branch. Repeat clicks cycle
  through coincident joints. Switching tabs preserves selection and branches.
  Inspector reports the zero-based GLB skin index and local GLB transforms
  (XYZ Euler degrees), which may differ from native limb IDs and game units.
  Show asset clears the joint selection.
- Orbit (left drag), pan (right drag), wheel zoom, Frame (F outside
  text and selection fields), Reset Camera, orthographic/perspective and axis views.
  The first load frames the model. Switching models or rebuilding preserves
  camera position, orbit target, zoom and projection in viewer coordinates.
  The grid and axes stay at the origin. **Relative Scale** (default on launch)
  uniformly scales the initial pose to a bounding box diagonal of 2 viewer units.
  **Absolute Scale** retains imported GLB dimensions, which may differ from
  in-game sizes. Both modes center the initial footprint on the fixed grid and
  place its lowest point at floor level. This offset and scale stay constant
  across clips, so jumps and root motion remain visible. Press F to frame the
  current pose if a model goes out of view. Scale changes affect display only.
  Trackpad two-finger scroll orbits with both axes inverted; pinch zooms. The hand and
  magnifier handles in the monitor pan and zoom when held and dragged (arrow
  keys also work when focused). On supported browsers, mouse dragging
  requests Pointer Lock for continuous movement with the cursor hidden.
  Release the mouse or press Escape to exit. If denied, ordinary bounded
  dragging still works. Auto input uses a wheel-delta heuristic:
  line/page events and common discrete wheel steps zoom, other pixel
  deltas orbit. Since browsers do not identify the device reliably, select
  Trackpad or Mouse wheel in the toolbar if Auto is incorrect. Pinch zoom
  remains available in either mode, including Safari gesture events.
  Grid and Axes can be toggled. Solid shading is an approximate two-sided clay
  material, not Fast64 or N64 material reproduction.
- The four panels resize with the row/column dividers. Double-click a panel
  heading or use its maximize button; Escape restores. Reset Workspace resets
  saved proportions, not the model or camera. Layout is saved per browser origin.
- Inspector reports source and GLB metrics, embedded image counts, imported
  texture formats, dynamic channel count and unresolved texture references.
- **Animation Timeline** opens Zoraban Girl’s Idle on frame 1 of 31, paused. The reference
  adapter imports the actor's idle C file through the pinned Fast64 non-Link
  importer. GLB keys are spaced at 30 Hz. The NTSC actor advances 20 samples
  per second at 1×, so all 31 frames play in 1.55 seconds. The time display
  shows the start of the selected frame and total clip duration at 1×.
  Drag or click the ruler to pause and inspect a pose. Use Home/End or the
  outer buttons for the first/last frame. Left/Right steps one frame
  (Shift steps five), even after using Pan or Zoom. Keyboard and step buttons
  wrap at either end independently of Loop. Text fields, dropdowns and
  panel splitters retain arrow navigation. Space toggles playback across the workspace, including
  buttons and dropdowns. Text entry keeps spaces. Use Enter to activate buttons. The speed
  selector changes playback from 0.25× to 2× without changing the pose keys.
  Play/Pause holds the current pose, Stop returns to frame 1, and Rest Pose
  toggles the bind pose. Loop defaults on and Autoplay defaults off. Both
  preferences persist per browser origin. Frame (F) refits the current pose.
  Models without animation clips retain their original pose.

### Cache and rebuild

The cache is under `output/viewer-cache/`, with a separate worker output
folder per generation. Other models use models/<hash of package/symbol>/.
One conversion runs at a time. Open checks the fingerprint before reuse.
Rescan refreshes library status. Fingerprinting includes the object's C/H/PNG/
INC files, actor overlay files, pinned dependencies and conversion code.
Uncommitted edits to these inputs invalidate the cache; external includes
outside those directories are covered only for indexed shared textures. Rebuild always regenerates.
The previous successful preview is retained on build errors. A confirmed
worker SIGSEGV after all conversion gates and the final report have completed may
be published only if the final GLB independently matches the recorded geometry
and skin metrics. This remains a visible backend warning. Unexpected exits,
incomplete reports and failed verification are rejected. Changes during
conversion reject publication; older generations and diagnostic logs are
retained locally for debugging (can be removed with the server stopped).
Inspector shows the overlay, effective actor scale,
source and reciprocal Fast64 import factor before viewport normalization.
When Fast64 finds no explicit scale, the viewer uses Actor_Init's 0.01
(factor 100). This is an assumption for unmapped actors or unrecognized
expressions. Runtime scale changes are outside this preview.
Game source is read-only and generated previews stay in the local cache.

## Run from the Hero of Blocks checkout

Prerequisites: CPython 3.11, Git, internet access for initial dependency setup,
disk space for the Blender wheel and its unpacked files (several GB recommended).
Target platforms are macOS ARM64 and WSL/Linux x86-64 (glibc 2.28+). The Blender
wheel may need OS-level shared libraries on Linux. No desktop Blender or
user-installed Fast64 add-on is used. CPython and Git are not bundled in 0.0.1.

```sh
python3.11 tools/3d-assets-lab/lab.py inventory
python3.11 tools/3d-assets-lab/lab.py setup
python3.11 tools/3d-assets-lab/lab.py probe
```

Setup installs bpy 4.5.4 in a local virtual environment and checks out exactly
the Fast64 revision already referenced by HoB's fast64-compat README. It does
not apply the separate scene-export patch, modify global Blender configuration,
or change game files. The bpy direct version is pinned; transitives are not yet
locked/hashes are not yet pinned. Local dependencies are ignored by Git.

The probe launches a fresh process with local Blender user paths. It first
exports a synthetic triangle, registers Fast64 and initializes OoT mode before
reading game-dependent settings. By default it imports the reference asset from
the local source directory using the pinned Fast64 skeleton importer. It
measures each stage and records mesh, vertex, triangle, armature, bone and
material counts before export.

The worker replaces Fast64 shader graphs with simple preview materials in the
disposable Blender process, retaining face material assignments, UVs and skins.
The adapter retains Fast64 flipbooks on the first sampled tile per material.
For En_Zl1 the actor uses indirect pointers. The adapter supplements the
segment bindings using the matching CI8 dimensions and palette offsets in
object_zl1.xml, including compatible alternatives outside the actor tables.
GLB extras (labFlipbooks) carry material bindings and additional PNGs.
Ordinary glTF viewers display the first frame. Unresolved
texture references are reported in the Inspector. The exporter embeds images
and checks the reference's 500 triangles and 23 source joints before publishing.

Existing installations can run without setup again:

```sh
tools/3d-assets-lab/dependencies/venv/bin/python tools/3d-assets-lab/lab.py probe
```

Read `tools/3d-assets-lab/output/probe.json` even if the command fails.
The worker has a default 120-second limit; use `--timeout 300` if needed.
Exit status 124 means a timeout, 1 a failed gate, and 0 successful completion
of the requested gates. A running stage is written before work starts, so
a timeout or crash can be diagnosed. Partial GLB files are never promoted to
`asset.glb` unless structural checks succeed. `smoke.glb` is only a
synthetic test, never a game model.

Use `probe --discover-only` for registration and discovery without asset
import. The optional `probe --profile path/to/profile.json` accepts a
trusted, reviewed alternative adapter profile. JSON keys are `operator`
(registered import operator), `scene_settings` (scene-relative RNA paths and
values), and `arguments` (operator keyword arguments).

The inventory command works without Blender and reports declaration candidates
and filenames, not parsed display lists, texture pixels, skeleton hierarchy
or decoded animation. By default it scans the local
`assets/objects/object_zoraban_girl` folder. Use `--asset` for another local
asset directory. All generated output stays in the ignored output directory.

## Tests

```sh
cd tools/3d-assets-lab
python3 -m unittest discover -s tests -v
# Timing and pose tests (Node 22+ after initial Three.js setup):
node tests/playback.mjs
node tests/preview.mjs
# Optional synthetic WebGL browser test (requires Playwright + Chromium):
HOB_TEST_BROWSER=1 python3 -m unittest discover -s tests -p test_viewer.py -v
```

See [architecture and verification](docs/ARCHITECTURE.md) and
[third-party credits](THIRD_PARTY_LICENSES.md).
