# Architecture and roadmap

The repository is the authoritative source. Keep asset discovery, adapter /
conversion, intermediate data, Three.js rendering, and workspace separate.
Prefer upstream Fast64 as-is and isolate version-specific RNA/API calls in
adapters. The local process can be restarted without restarting the future
workspace. Local Blender preferences are redirected; this is not a security
sandbox. Only run trusted dependency code and import profiles.

The agreed future intermediate is GLB plus versioned OoT metadata (source
symbols, limb indices, N64 material/texture state, animation frame and rotation
conventions). Do not confuse glTF's standard material model with N64 combiner
fidelity. Keep the source data authoritative. Metadata beyond the source
inventory is not yet implemented. No asset writer exists.

## Roadmap

| Version | Scope |
| --- | --- |
| 0.0.1 | Research, setup, compatibility and source inventory |
| 0.0.2 | First verified model viewer, orbit/pan/zoom |
| 0.0.2.1 | Navigation polish: trackpad orbit/pinch, pan/zoom handles |
| 0.0.3 | Materials and textures |
| 0.0.4 | Skeleton and limb inspection |
| 0.0.5 | Animation playback |
| 0.0.6 | Animation timeline and inspection |
| 0.0.7 | Generalized asset library |
| 0.1 | Consolidation, tests, UI polish, documentation |

Later: export, retargeting, camera preview, scene direction and shared services.
Do not start rewriting Fast64 or building the monitor before checking the
headless importer. N64TexConv already lives under tools/assets/n64texconv;
reuse it if needed rather than installing a second copy.

## Reference asset and gates

Local source folder: assets/objects/object_zoraban_girl. Model and idle
animation are separate C/H pairs. Known symbols from the source headers:
`gZorabanGirlSkel` and `gZorabanGirlSkelObject_bg_anim_009890Anim`.
Use the real local asset declarations, not generated substitutes.

1. Local source inventory finds model and animation declarations.
2. Isolated bpy starts and exports synthetic geometry to a valid GLB.
3. Pinned Fast64 imports/registers without a desktop Blender session.
4. Discover actual registered import settings and test whether poll succeeds.
5. Establish a verified version-specific profile, import host-local asset,
   inspect geometry/armature/materials, and export a GLB.
6. Compare native structure and visual output against a trusted reference
   before declaring model/texture/skeleton/animation fidelity.

## Verification on 2026-12-31

The build environment had CPython 3.12 and no bpy. pip reported no matching
distribution and direct Fast64 Git access failed TLS verification. The
upstream source could not be retrieved via the connected repository API.
No certificate checks were disabled. This means runtime gates 2–6 are
unverified, not failed due to a demonstrated Fast64 incompatibility.
The local setup and diagnostic scripts are the next test on the target
machine. No GLB based on the reference asset was generated.


## macOS experiment follow-up (2026-12-31)

The user's local macOS ARM64 test confirmed all five original probe gates:
source inventory (237 declaration candidates), standalone bpy 4.5.4 LTS,
synthetic GLB, pinned Fast64 registration, and real importer discovery.
A local profile selecting OoT, the active repo and the generic skeleton
importer successfully loaded the reference asset (500 triangles reported by
Fast64). The original GLB exporter stalled in mesh extraction for over ten
minutes and the user stopped it. A dynamic segment texture warning was
also observed. Fast64 and bpy were not modified.

The updated probe sets OoT before inspecting properties, defaults to the
successful reference profile, records import and GLB metrics and timing,
and explicitly detaches material slots before geometry-only export with
skins. This is a new experiment: the material graph is a candidate cause,
not a proven diagnosis. The target-machine export and visual fidelity remain
unverified; do not mark 0.0.1 complete until checked. Materials, N64
combiner/texture fidelity and animation playback remain later milestones.


## Geometry export isolation follow-up

The macOS geometry-only test reported 2.8814 seconds for import, 500 triangles,
264 vertices, 23 bones and 58 material names. Blender reported a 0.007831-second
GLB export, but the structural check rejected 532 rather than 500 exported
triangles. The log showed an extra Fast64 material-library plane mesh. The
updated worker scopes the import to new scene objects and rig relationships,
explicitly selects the resulting meshes and armatures, and prevents unselected
objects from entering the GLB. The report lists included and excluded objects.
The reference check now expects 23 source bones and tests their names in the
exported skin (additional exporter-generated joints are allowed). Static
imports without rigs are provisionally scoped by new mesh objects and known
library helpers; general asset isolation is still a later milestone.
The new selection and skin checks are covered by offline unit tests; the
target-machine end-to-end rerun remains pending.


The next macOS rerun failed at the synthetic triangle because its just-linked
object was not yet present in the background context's view layer. The worker
now explicitly updates the view layer after Fast64 import, before establishing
the export selection, and after setting the selection/detaching materials.
The selection test simulates delayed view-layer membership. Target-machine
confirmation is pending.


## 0.0.2 — Model Viewer

The user's macOS retry of the fixed 0.0.1 worker passed all eight gates:
500 source/export triangles, 264 source vertices, 23 source bones checked
in the skin, import 2.7513s, export and checks 0.0303s. The dynamic texture
and Blender shutdown-memory warnings remain noted; WSL is not tested.

The launcher serves the four-panel workspace on a dedicated loopback origin.
The local Three.js dependency is pinned by version and SHA-512 archive
integrity, installed on demand using Python stdlib only. The preview loads
only the currently published GLB; the server uses an independent background
cache/build service and the existing isolated bpy worker. Each generation
has its own report, log and output. The cache uses source/adapter fingerprints;
external includes outside the reference source/actor folders are not tracked
yet. Builds are serialized within one server; the prior generation survives
failed rebuilds. Multiple simultaneous launcher processes sharing a checkout
are not an intended workflow. No native renderer or asset writer is added.

Asset-free tests on Linux passed: eleven foundation tests, two cache/HTTP tests, and an opt-in Chromium WebGL integration test with a synthetic tetrahedron. The browser test covers GLB loading, controls, panel resize/maximize, and reload after rebuild. The 1280×720 workspace was visually checked with the synthetic fixture. The real-reference preview and macOS/WSL launcher behavior are not yet verified.

### Worker shutdown follow-up

On macOS the first 0.0.2 conversion passed the asset GLB stage (0.0279s) but the launcher rejected exit 245, consistent with a wrapped negative process return code of -11. The supervisor now records the raw subprocess return code and normalizes signals to shell exit status. Only a confirmed SIGSEGV after all eight gates and the final report pass can be accepted, and only after independent GLB metric and source-joint revalidation. A warning remains visible in the Inspector. All other nonzero exits, timeouts, missing reports and mismatched GLBs fail closed; this is not a fix for Blender's shutdown error itself. Target machine verification is pending.

## 0.0.2.1 — Navigation Polish

The user confirmed the real Zoraban Girl preview on macOS, recognized its
folded rest pose from Fast64/Blender, and approved the viewer controls.
The existing worker shutdown warning remains, and WSL is not tested.

The browser input adapter (navigation.js) separates wheel classification
from the renderer. It reuses the pinned r180 OrbitControls rotation, pan,
dolly and camera limits, without modifying the dependency. Its underscore
methods are version-specific and need testing on Three.js upgrades.
Pixel wheel events do not reliably identify a physical mouse versus a
trackpad; Auto uses discrete-delta heuristics, with explicit Trackpad and
Mouse wheel overrides. Ctrl-wheel pinch and Safari scale gestures zoom in
either mode. Pointer-captured overlay handles pan or zoom without moving
the canvas pointer or changing the native OrbitControls bindings. No
converter, asset cache or game source changes are required.
