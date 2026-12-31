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
exports a synthetic triangle to validate bpy and GLB independently, then tries
Fast64 registration and records real import operators and scene RNA settings.
It does not invent an import operator or assume a UI context exists.
Read `tools/3d-assets-lab/output/probe.json` even if the command fails.
Exit status 2 means the discovery gates passed but a verified import profile
is still needed. Exit status 1 means a gate failed. A crash may leave a partial
report. `smoke.glb` is only a synthetic test, never a game model.

The optional `probe --profile path/to/profile.json` is intended for a trusted,
reviewed adapter profile after actual RNA discovery. The JSON keys are
`operator` (registered import operator), `scene_settings` (scene-relative
RNA property paths and values), and `arguments` (operator keyword arguments).
It must target the local source files and appropriate game settings. No
verified Fast64 profile is shipped yet; the command will not pretend to import
the reference asset. A successful profile must produce polygonal meshes before
exporting `asset.glb`. This is not a fidelity or animation parity test.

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
