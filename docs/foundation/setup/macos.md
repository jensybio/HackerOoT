# macOS Development Environment

This guide describes the macOS development environment
used by projects based on HackerOoT Foundation.

The setup supports native development on Apple Silicon,
including a locally built MIPS GCC cross-compiler.

## Tested environment

| Component | Version |
|---|---|
| Hardware | MacBook Air, Apple Silicon |
| Architecture | ARM64 |
| macOS | 14.6.1 |
| GNU Make | 4.4.1 |
| Python | 3.15.3 |
| MIPS GCC | 14.3.0 |
| Target | mips-linux-gnu |
| ROM version | NTSC 1.0 US |
| Emulator | ares |
| Editor | Visual Studio Code |

The environment was successfully used to build and
playtest both Hero of Blocks and an unmodified HackerOoT
worktree on December 22, 2026.

The installation procedure below was reconstructed from
the original setup. A complete installation on a fresh
machine remains to be verified.

## Quick Start

For an existing, configured development environment,
open a terminal in the project directory.

```bash
source .venv/bin/activate
gmake -j$(nproc) VERSION=ntsc-1.0
```

The resulting ROM should be located at:

```text
build/ntsc-1.0/hackeroot-ntsc-1.0.z64
```

If the MIPS compiler cannot be found, see the
troubleshooting section below.

## 1. System dependencies

Install the Xcode Command Line Tools if necessary.

```bash
xcode-select --install
```

Install [Homebrew](https://brew.sh/) and ensure it is
available in the terminal.

```bash
brew --version
```

Install the development dependencies.

```bash
brew update
brew install coreutils make python3 bash clang-format libxml2 libiconv
brew install autoconf automake cmake pkgconf
brew install gmp mpfr libmpc
brew install mips-linux-gnu-binutils
```

Verify the essential tools.

```bash
gmake --version
python3 --version
which nproc
which mips-linux-gnu-as
which mips-linux-gnu-ld
```

Use GNU Make from Homebrew through the `gmake` command.
The version of Make bundled with the tested macOS
installation was GNU Make 3.81.

## 2. MIPS GCC cross-compiler

HackerOoT requires a compiler capable of generating MIPS
machine code.

The MIPS assembler and linker are provided by binutils.
The GCC compiler is built separately.

This compiler can be shared by multiple projects and
Git worktrees.

### 2.1 Download GCC

Create a dedicated directory outside the project.

```bash
mkdir -p "$HOME/.local/src/mips-gcc"
cd "$HOME/.local/src/mips-gcc"
```

Download GCC 14.3.0.

```bash
curl -fLO https://gcc.gnu.org/pub/gcc/releases/gcc-14.3.0/gcc-14.3.0.tar.xz
```

Verify the downloaded archive against the official GCC
release before continuing.

Extract the source archive.

```bash
tar -xf gcc-14.3.0.tar.xz
```

Create a separate build directory.

```bash
mkdir -p build
cd build
```

Use a fresh build directory when changing compiler
configuration or GCC versions.

### 2.2 Configure GCC

```bash
../gcc-14.3.0/configure \
    --target=mips-linux-gnu \
    --prefix="$HOME/.local/mips-gcc" \
    --enable-languages=c \
    --without-headers \
    --disable-bootstrap \
    --disable-multilib \
    --disable-nls \
    --disable-werror \
    --disable-libsanitizer \
    --with-gmp="$(brew --prefix gmp)" \
    --with-mpfr="$(brew --prefix mpfr)" \
    --with-mpc="$(brew --prefix libmpc)" \
    --with-as="$(which mips-linux-gnu-as)" \
    --with-ld="$(which mips-linux-gnu-ld)"
```

This configuration builds a C cross-compiler and
installs it in the current user's home directory.

### 2.3 Build and install GCC

```bash
set -o pipefail
time gmake -j4 all-gcc 2>&1 | tee ../gcc-build.log
```

After a successful build, install the compiler.

```bash
gmake install-gcc
```

The installation directory is:

```text
$HOME/.local/mips-gcc/
```

Verify the installation directly.

```bash
~/.local/mips-gcc/bin/mips-linux-gnu-gcc --version
~/.local/mips-gcc/bin/mips-linux-gnu-gcc -dumpmachine
```

Expected target:

```text
mips-linux-gnu
```

### 2.4 Configure PATH

Add the following line to `~/.zshrc` if it is not
already present.

```bash
export PATH="$HOME/.local/mips-gcc/bin:$PATH"
```

Open a new terminal or reload the configuration.

```bash
source ~/.zshrc
```

Verify that the compiler is available.

```bash
which mips-linux-gnu-gcc
mips-linux-gnu-gcc --version
mips-linux-gnu-gcc -dumpmachine
```

Configure PATH before activating Python virtual
environments whenever possible.

## 3. Python virtual environment

Open a terminal in the project root.

Each project or worktree should have its own virtual
environment to allow independent dependency management.

```bash
python3 -m venv .venv
source .venv/bin/activate
```

Install the required Python packages.

```bash
python -m pip install --upgrade pip
python -m pip install -r requirements.txt
```

Verify the environment.

```bash
which python
python --version
python -m pip check
```

Expected result:

```text
No broken requirements found.
```

HackerOoT also provides a `venv` Make target which is
automatically invoked by `setup`.

Manual installation is useful when inspecting or
troubleshooting Python dependencies.

## 4. Base ROM

Provide your own copy of the supported base ROM.

The tested configuration uses the US NTSC 1.0 version
of The Legend of Zelda: Ocarina of Time.

Place the ROM at:

```text
baseroms/ntsc-1.0/baserom.z64
```

Verify the checksum.

```bash
md5 baseroms/ntsc-1.0/baserom.z64
```

Expected MD5:

```text
5bd1fe107bf8106b2ab6650abecd54d6
```

Verify that Git ignores the ROM.

```bash
git check-ignore -v baseroms/ntsc-1.0/baserom.z64
```

Base ROMs must remain local and should never be
committed to the repository.

## 5. Project setup

Run the following command from the project root.

```bash
gmake setup -j$(nproc) VERSION=ntsc-1.0
```

This prepares the Python environment, builds project
tools, decompresses the base ROM and extracts the
required game assets.

The initial setup may take several minutes.

Run setup separately for each worktree that requires
a functioning build environment.

## 6. Building the project

### Standard development build

```bash
gmake -j$(nproc) VERSION=ntsc-1.0
```

### Build with debug features disabled

```bash
gmake -j$(nproc) VERSION=ntsc-1.0 DEBUG_FEATURES=0
```

Use a clean build when changing build configuration
to avoid reusing incompatible object files.

The development configuration has been playtested.
The non-debug configuration requires separate testing.

### Clean build

```bash
gmake clean VERSION=ntsc-1.0
gmake -j$(nproc) VERSION=ntsc-1.0
```

The `clean` target removes generated build files while
preserving extracted assets.

## 7. Multiple Git worktrees

The following resources are shared across projects:

- Homebrew packages
- MIPS binutils
- MIPS GCC cross-compiler
- System configuration
- Git object database within the same repository

The following resources are maintained independently
in each buildable worktree:

- Python virtual environment
- Base ROM
- Extracted assets
- Compiled project tools
- Build output

When switching between worktrees, deactivate the
previous Python environment before activating another.

```bash
deactivate
cd ../In-First-Person
source .venv/bin/activate
```

Verify the active environment before building.

```bash
which python
which mips-linux-gnu-gcc
git status
```

## 8. Troubleshooting

### MIPS GCC command not found

Example error:

```text
bash: line 1: mips-linux-gnu-gcc: command not found
```

Verify that the compiler exists.

```bash
ls -la ~/.local/mips-gcc/bin/
```

Test the compiler directly.

```bash
~/.local/mips-gcc/bin/mips-linux-gnu-gcc -dumpmachine
```

If this succeeds, inspect PATH.

```bash
echo "$PATH" | tr ':' '\n'
```

Restore the compiler directory in the current session.

```bash
export PATH="$HOME/.local/mips-gcc/bin:$PATH"
```

Verify the permanent configuration.

```bash
grep -n 'mips-gcc' ~/.zshrc
```

A Python virtual environment may restore an earlier
PATH value when deactivated. This can remove PATH
entries added after the environment was activated.

### Unexpected Make version

Check both available Make installations.

```bash
make --version
gmake --version
```

Use `gmake` on macOS with the Homebrew installation.

### Untracked macOS debug symbols

Generated `.dSYM` directories may appear as untracked
files after compiling project tools.

For example:

```text
tools/Flips/flips.dSYM/
```

Add the following pattern to the repository's local
`info/exclude` file.

```gitignore
*.dSYM/
```

Locate the file using:

```bash
git rev-parse --git-path info/exclude
```

This exclusion is shared by linked worktrees and
remains local to the repository.

### Audio extraction warnings

The following warnings were observed during successful
setup and development builds:

- Unaccounted data in Soundfont 1.
- Incomplete extraction coverage in Soundfont 37.
- Incomplete coverage in SampleBank 4.

These warnings did not prevent successful builds or
the initial gameplay tests. Investigate them separately
if audio problems occur.

### Parallel build errors

When compiling with multiple jobs, output from
different processes may be interleaved.

The final warning displayed before a build stops may
be unrelated to the actual failure.

Retry with a single job for easier diagnosis.

```bash
gmake -j1 VERSION=ntsc-1.0
```

## 9. Development checklist

- [ ] Xcode Command Line Tools installed
- [ ] Homebrew dependencies installed
- [ ] GNU Make available
- [ ] MIPS assembler and linker available
- [ ] MIPS GCC installed
- [ ] PATH configured
- [ ] Python environment prepared
- [ ] Python dependencies verified
- [ ] Base ROM checksum verified
- [ ] Project setup completed
- [ ] ROM built successfully
- [ ] ROM tested in an emulator