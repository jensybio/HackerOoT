# 3D Assets Lab 0.0.1 — Technical Foundation

Experimental, source-first asset inspection for Hero of Blocks (HackerOoT).
This is a command-line compatibility experiment, not yet a model viewer.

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

The current GLB experiment is **geometry only**: materials are detached from
meshes in the disposable worker and Blender exports without materials or
animations, retaining skin data. For skeletons the probe scopes new scene
objects to the imported rigs and their attached meshes, then exports only
that selection. It reports excluded helper meshes and checks the reference
500 triangles and 23 source bones, including bone names in exported skins.
No source files or dependency code are changed. The GLB container and
triangle/skin metrics are checked before
publishing `asset.glb`; this is not a full glTF conformance or fidelity test.
Texture and material translation will be addressed separately.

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
```

See [architecture and verification](docs/ARCHITECTURE.md) and
[third-party credits](THIRD_PARTY_LICENSES.md).
