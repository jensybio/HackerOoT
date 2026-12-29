"""Build the isolated audio task and run it with a process timeout."""
import argparse
import hashlib
import os
from pathlib import Path
import platform
import shlex
import subprocess
import sys
import tempfile

import rsp

RUNTIME = "e4342ae030a9d94aa97a81aafd3368ed7daa74df"
DEPS = rsp.BUILD / "dependencies"


def checkout(name, rev, required):
    src = DEPS / rev / "source"
    if not (src / required).is_file():
        src.mkdir(parents=True, exist_ok=True)
        git = ["git", "-C", str(src)]
        if not (src / ".git").is_dir():
            subprocess.run(git + ["init", "-q"], check=True)
        subprocess.run(git + ["fetch", "--depth=1", "https://github.com/N64Recomp/" + name + ".git", rev],
                       check=True)
        subprocess.run(git + ["checkout", "--detach", rev], check=True)
    return src


def compile_runner(source, binary, voice=False):
    rt = checkout("N64ModernRuntime", RUNTIME, "librecomp/src/rsp.cpp")
    generator = checkout("N64Recomp", rsp.REV, "include/recomp.h")
    includes = [rt / "librecomp/include", rt / "librecomp/include/librecomp",
                rt / "ultramodern/include", generator / "include"]
    flags = ["-std=c++20", "-O0", "-g", "-UNDEBUG", "-include", "cstring"]
    if voice == "stream":
        flags.extend(["-O2", "-DZ64_STREAM"])
    arch = platform.machine().lower()
    if arch == "x86_64":
        flags.append("-msse4.1")
    elif arch in ("arm64", "aarch64"):
        includes.append(rt / "thirdparty/sse2neon")
    else:
        raise ValueError(f"Untested RSP vector architecture: {arch}")
    if source.name == "rsp_fixture.cpp":
        flags.append("-DZ64_FIXTURE")
    cmd = shlex.split(os.environ.get("CXX") or "c++")
    args = cmd + flags + ["-I" + str(rsp.ROOT / "rsp")]
    for directory in includes:
        args.extend(["-isystem", str(directory)])
    files = [rsp.ROOT / "rsp/runner.cpp", rt / "librecomp/src/rsp.cpp",
             source, rsp.BUILD / "task.o"]
    if voice:
        args.extend(["-DZ64_VOICE", "-Wl,-dead_strip" if platform.system() == "Darwin" else "-Wl,--gc-sections"])
        files.extend([rsp.BUILD / ("seq0_voice.o" if voice in ("seq0", "stream") else "voice.o"), rsp.BUILD / "native_effects.o", rsp.BUILD / "native_data.o"])
        if voice in ("seq0", "stream"):
            files.extend([rsp.BUILD / "manager.o", rsp.BUILD / "params.o"])
    stamp = binary.with_suffix(".inputs")
    # Include the pinned runtime headers as well as local inputs. Both
    # runners share task.o but use separate binaries and build signatures.
    digest = hashlib.sha256(repr(args).encode())
    digest.update(subprocess.check_output(cmd + ["--version"]))
    for path in files + [Path(__file__), rsp.ROOT / "rsp/task.h", rsp.ROOT / "rsp/voice.h", rsp.ROOT / "rsp/reference.hpp", rsp.ROOT / "rsp/assets.hpp",
                         generator / "include/recomp.h", rt / "ultramodern/include/ultramodern/ultra64.h",
                         *sorted((rt / "librecomp/include/librecomp").glob("rsp*.hpp"))]:
        digest.update(path.read_bytes())
    if arch in ("arm64", "aarch64"):
        digest.update((rt / "thirdparty/sse2neon/sse2neon.h").read_bytes())
    if binary.is_file() and stamp.is_file() and stamp.read_text() == digest.hexdigest():
        print(f"Reusing {binary.name} on {arch}", flush=True)
        return
    print(f"Compiling {source.name} with {RUNTIME[:9]} on {arch}", flush=True)
    stamp.unlink(missing_ok=True)
    subprocess.run(args + files + ["-o", binary], check=True)
    stamp.write_text(digest.hexdigest())


def execute(binary, folder, *extra, **kwargs):
    return subprocess.run([binary, folder / "aspMainText", folder / "aspMainData", *extra],
                          timeout=kwargs.pop("timeout", 10), **kwargs)


def self_test():
    print("Harness only: synthetic callback, no game microcode", flush=True)
    binary = rsp.BUILD / "rsp_fixture"
    compile_runner(rsp.ROOT / "tests/rsp_fixture.cpp", binary)
    with tempfile.TemporaryDirectory() as tmp:
        folder = Path(tmp)
        (folder / "aspMainText").write_bytes(bytes(rsp.TEXT_SIZE))
        data = bytearray(rsp.DATA_SIZE)
        data[:2] = bytes([0xA1, 0xB2])
        (folder / "aspMainData").write_bytes(data)
        execute(binary, folder, check=True)
        data[2] = 1
        (folder / "aspMainData").write_bytes(data)
        negative = execute(binary, folder, capture_output=True)
        if negative.returncode != 1 or b"RDRAM 0x00005FFC" not in negative.stderr:
            raise ValueError("Guard corruption self-test failed")
        print("[PASS] Deliberate out-of-buffer write detected")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--fixture", action="store_true")
    parser.add_argument("--assets", type=Path)
    args = parser.parse_args()
    if args.fixture:
        self_test()
        return
    binary, folder = prepare_runner()
    if args.assets:
        execute(binary, folder, args.assets, check=True)
        return
    execute(binary, folder, check=True)
    print("[PASS] RSP verification: 8 commands, 44 tasks, all buffers matched")


def prepare_runner(voice=False):
    folder = rsp.input_folder()
    settings = rsp.config(folder, rsp.inspect_inputs(folder))
    directory = rsp.BUILD / "generated"
    source = directory / "aspMain.cpp"
    cfg = directory / "aspMain.toml"
    if (not source.is_file() or not cfg.is_file() or cfg.read_text() != settings
            or source.stat().st_mtime_ns < (folder / "aspMainText").stat().st_mtime_ns):
        rsp.translate(rsp.toolchain(), directory, settings)
    else:
        print("Reusing", source)
    binary = rsp.BUILD / ("rsp_stream" if voice == "stream" else "rsp_seq0" if voice == "seq0" else "rsp_voice" if voice else "rsp_task")
    compile_runner(source, binary, voice)
    return binary, folder


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.SubprocessError) as error:
        sys.exit(f"RSP task: {error}")
