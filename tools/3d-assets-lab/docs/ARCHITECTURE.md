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
