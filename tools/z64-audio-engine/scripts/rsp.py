"""Prepare and translate the local HoB NTSC 1.0 audio microcode."""
import argparse
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build"
REV = "598ce2080004a5672d604dceadbda436045307b7"
URL = "https://github.com/N64Recomp/N64Recomp.git"
TEXT_SIZE = 0xFB0
DATA_SIZE = 0x2E0
IMEM = 0x04001000


def inspect_inputs(folder):
    for name, size in (("aspMainText", TEXT_SIZE), ("aspMainData", DATA_SIZE)):
        path = folder / name
        if not path.is_file():
            raise ValueError(f"Missing {path}. Use a locally extracted NTSC 1.0 checkout or set RSP_INCBIN.")
        if path.stat().st_size != size:
            raise ValueError(f"{path}: expected {size} bytes, got {path.stat().st_size}")
    if len(set((folder / "aspMainText").read_bytes())) < 2:
        raise ValueError("Empty or uniform aspMainText")
    # Check the PAL 1.1 table-location hypothesis against the local NTSC data.
    targets = struct.unpack_from(">24H", (folder / "aspMainData").read_bytes(), 0x10)
    for index, target in enumerate(targets):
        if target % 4 or not 0x1000 <= target < 0x1000 + TEXT_SIZE:
            raise ValueError(f"Invalid jump slot {index}: 0x{target:04X}. Check version, table offset and byte order.")
    print(f"Inputs: {folder}\nText: {TEXT_SIZE} bytes, data: {DATA_SIZE} bytes")
    print("Jump slots:", " ".join(f"{n:04X}" for n in targets))
    return targets


def config(folder, targets):
    # The input is already the extracted text. No CPU VRAM or ROM offset.
    path = json.dumps(str((folder / "aspMainText").resolve()), ensure_ascii=False)
    return (f'text_offset = 0\ntext_size = 0x{TEXT_SIZE:X}\ntext_address = 0x{IMEM:08X}\n'
            f'rom_file_path = {path}\noutput_file_path = "aspMain.cpp"\n'
            'output_function_name = "aspMain"\n'
            'extra_indirect_branch_targets = [' + ', '.join(f'0x{x:04X}' for x in targets) + ']\n')


def executable(path):
    if not path.is_file() or not os.access(path, os.X_OK):
        raise ValueError(f"Expected executable at {path}")
    return path


def toolchain():
    override = os.getenv("RSPRECOMP")
    if override:
        print("Using caller-supplied executable (revision unverified)")
        return executable(Path(override).expanduser().resolve())
    base = BUILD / "dependencies" / REV
    src, out = base / "source", base / "cmake"
    binary = out / "RSPRecomp"
    if binary.is_file():
        return executable(binary)
    if not shutil.which("cmake"):
        raise ValueError("CMake 3.20+ required. On macOS use brew install cmake, or set RSPRECOMP.")
    base.mkdir(parents=True, exist_ok=True)
    if not (src / ".git").is_dir():
        subprocess.run(["git", "init", "-q", str(src)], check=True)
    git = ["git", "-C", str(src)]
    subprocess.run(git + ["fetch", "--depth=1", URL, REV], check=True)
    subprocess.run(git + ["checkout", "--detach", REV], check=True)
    subprocess.run(git + ["submodule", "update", "--init", "--recursive"], check=True)
    subprocess.run(["cmake", "-S", str(src), "-B", str(out), "-G", "Unix Makefiles",
                    "-DCMAKE_BUILD_TYPE=Debug"], check=True)
    subprocess.run(["cmake", "--build", str(out), "--target", "RSPRecomp", "--parallel", "2"], check=True)
    return executable(binary)


def translate(tool, directory, settings):
    directory.mkdir(parents=True, exist_ok=True)
    # A failed run must never present an older translation as a new result.
    output = directory / "aspMain.cpp"
    with tempfile.TemporaryDirectory(dir=directory) as tmp:
        cfg = Path(tmp) / "aspMain.toml"
        cfg.write_text(settings, encoding="utf-8")
        run = subprocess.run([str(tool), str(cfg)], cwd=tmp, stdout=subprocess.PIPE,
                             stderr=subprocess.STDOUT, text=True, timeout=90)
        log = run.stdout
        (directory / "recomp.log").write_text(log, encoding="utf-8")
        if run.returncode or "Unhandled" in log:
            raise ValueError(f"RSPRecomp exit {run.returncode}. See {directory / 'recomp.log'}\n{log[-1000:]}")
        generated = Path(tmp) / "aspMain.cpp"
        code = generated.read_text(encoding="utf-8") if generated.exists() else ""
        if ("RspExitReason aspMain(" not in code or "RspExitReason::Unsupported" in code
                or "RspExitReason::ImemOverrun" not in code or not code.rstrip().endswith("}")):
            raise ValueError("Missing, unsupported or incomplete aspMain output")
        missing = set(re.findall(r"goto (L_[0-9A-F]+);", code)) - set(re.findall(r"(L_[0-9A-F]+):", code))
        if missing:
            raise ValueError(f"Unresolved generated labels: {sorted(missing)}")
        cfg.replace(directory / cfg.name)
        generated.replace(output)
    print(f"Generated {output} ({output.stat().st_size} bytes). Execution remains untested.")


def input_folder():
    return Path(os.getenv("RSP_INCBIN") or ROOT.parents[1] / "extracted/ntsc-1.0/incbin").expanduser().resolve()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=["check", "toolchain", "generate"])
    action = parser.parse_args().action
    folder = input_folder()
    print("N64Recomp default revision:", REV, flush=True)
    if action == "toolchain":
        print(toolchain())
        return
    directory = BUILD / "generated"
    if action == "generate":
        for name in ("aspMain.cpp", "aspMain.toml", "recomp.log"):
            (directory / name).unlink(missing_ok=True)
    targets = inspect_inputs(folder)
    if action == "check":
        print("Structural checks passed. No translation requested.")
        return
    translate(toolchain(), directory, config(folder, targets))


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.SubprocessError) as error:
        sys.exit(f"RSP: {error}")
