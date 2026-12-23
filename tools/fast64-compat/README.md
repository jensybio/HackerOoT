# Fast64 compatibility for Hero of Blocks

This local scene exporter patch targets [Fast64 2.8.0](https://github.com/Fast-64/fast64/tree/7dc7771f0f5ee3f5c4045cc3102e2865b6e3b97a) and the HackerOoT scene definitions in HoB at 4d6cda686. It was developed with AI assistance for this project. No changes are submitted to Fast64 or HackerOoT upstream.

## Install

Close Blender. From the HoB checkout, use Python 3.11+ with Git available on PATH. On Windows run these in PowerShell with native Python (replace `python3` with `py -3`).

```sh
python3 tools/fast64-compat/install.py --status
python3 tools/fast64-compat/install.py
python3 tools/fast64-compat/install.py --status
```

Discovery looks under Blender 4.5 in the current user's scripts/addons and extensions folders. If multiple installations exist or Blender uses a custom location, append `--path "/path/to/fast64-main"` to each command. Select the add-on directory containing `fast64_internal`. WSL requires an explicit path to the Windows installation.

The installer compares normalized SHA-256 hashes for all eight target files, applies the patch to a temporary copy with Git, checks the output hashes and Python syntax, and saves the original bytes under `~/.hob-fast64/`. Each installation path has its own ZIP. The installer preserves normal LF or CRLF endings and tries to roll back on write errors. A repeated install is a no-op. Status checks the source on disk. Restart Blender to load changes.

## Export and verify

1. Save a separate copy of the blend file and preserve any uncommitted scene work before exporting. Use OOT, Feature Set HackerOoT, Export ifdefs enabled, and the HoB checkout as Decomp Path.
2. Disable Custom Export Path. Use the existing custom scene name `zoraban_test`, subfolder `dungeons`, Export as Single File, and Material Animated draw config. Keep the existing two-texture scroll on segment 0x08.
3. Export once. Inspect the changes before building. An earlier failed export may have left changes in the scene table or spec. The installer leaves all game files untouched.

```sh
git status --short
git --no-pager diff -- include/tables/scene_table.h spec/spec
git grep -nE 'SCENE_CMD_ANIMATED_MATERIAL_LIST|SCENE_CMD_ROOM_BEHAVIOR|SPAWN_ROT_FLAGS' -- assets/scenes/dungeons/zoraban_test
```

Expect one SCENE_ZORABAN_TEST entry at 0x72, four room behavior arguments, no SPAWN_ROT_FLAGS, and an animated material command with MATERIAL_CAM_PARAMS. Build normally and test the door, rotating actors, animated fog, a rough tile and a stack. Repeat export to check stability.

## Scope and removal

The patch separates the OoT scene layout from the animated material capability. It changes scene table and spec handling, scene and room commands, actor and spawn rotations, and MM-specific map and actor cutscene metadata in the HackerOoT preset. It affects every project using that preset in this add-on installation. Other presets keep their original selection logic. MM-specific scene features, cutscene conversion and importer compatibility are outside this patch's scope.

Close Blender before restoring the original files.

```sh
python3 tools/fast64-compat/install.py --uninstall
```

Keep the backup until restoration is verified. Uninstall before upgrading Fast64. If status reports unknown or mixed files, preserve local edits and compare against a clean copy of the supported revision. Do not force the patch onto a new version.
