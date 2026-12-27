# Contributing

1. Read [LEGAL.md](LEGAL.md).
2. Set up the build with your own `SCUS_975.01`: the quick start below, or
   [docs/build/building.md](docs/build/building.md) for every step in detail. The PAL and the Japanese executable are
   optional: [docs/build/versions.md](docs/build/versions.md).
3. Follow [docs/contributing/workflow.md](docs/contributing/workflow.md): how a change is checked, what counts as a
   match and what changes the generated code.

## Quick start

Everything runs on Linux, or on Windows in WSL (Ubuntu).

1. Packages: `sudo dpkg --add-architecture i386 && sudo apt update && sudo apt install git python3 python3-venv curl
   xz-utils libc6:i386 binutils-mips-linux-gnu`. The compilers are 32-bit programs and need `libc6:i386`; the last
   package is for `--diff` below.
2. Executable: copy `SCUS_975.01` from your own disc into `baserom/` and run `python3 tools/check_baserom.py`.
3. Split it once. splat goes into a virtual environment, because current Ubuntu does not let `pip` install into the
   system. The result, `asm/`, is read by every tool:

   ```
   python3 -m venv .venv
   .venv/bin/pip install "splat64[mips]==0.50.1"
   .venv/bin/python -m splat split config/SCUS_975.01.yaml
   ```

4. Compilers: five releases of Sony's EE GCC, unpacked side by side in `~/ee-toolchains/`. They come from the [compiler
   collection of decomp.me](https://github.com/decompme/compilers/releases/tag/compilers). Archives and folder names:
   [docs/build/building.md](docs/build/building.md). `x040921` (3.2, build 040921) alone is enough to check the game's
   own code with `tools/check_one.sh`; the full build needs all five.
5. Check one function: `bash tools/check_one.sh src/m2c/003A/I3dCollisionData_findKey.c --diff`. It takes seconds and shows your
   code next to retail where they differ.
6. Before a pull request: `bash tools/prepush.sh`. It checks the repository, builds NTSC-U and every other version that
   is set up, and fails if a function differs or has no matching source. This takes a few minutes with many processor
   cores.

## What there is to do

Every function matches and has a name. The work that is left is to make the sources better while they keep matching:
real types, names for variables and fields, shared headers, fewer matching devices, the game's data, and descriptions
of how things work. See [docs/contributing/workflow.md](docs/contributing/workflow.md#what-is-left-to-do) and
[docs/ROADMAP.md](docs/ROADMAP.md).

Fork, then send a pull request. Say in the project chat ([Discord](https://discord.gg/NeUzz78wzC)) which files you are
working on, so that nobody does the same ones twice.

## Rules

- A function counts as matched only when the check says `OK (matches)` with `0 unresolved`. Report a partial match as
  partial; it does not go into `src/`.
- Every function has to keep matching in every version that has it.
- One function or a small related group per change. Say what you checked, how, and for which versions. Claim only what
  you checked.
- Names and types follow [docs/contributing/style.md](docs/contributing/style.md). Guesses are marked as guesses.
- A matching device gets a comment that begins with `matching device:` and says what it does.
- Never add game files, disassembly, extracted data or compiler binaries ([LEGAL.md](LEGAL.md)).
- Code from another project keeps its license notice and gets an entry in
  [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
