# Contributing

1. Read [LEGAL.md](LEGAL.md).
2. Put your own `SCUS_975.01` in `baserom/` and run `python3 tools/check_baserom.py`. The PAL executable
   `SCES_536.42` is optional: [docs/build/versions.md](docs/build/versions.md).
3. Follow [docs/contributing/workflow.md](docs/contributing/workflow.md).

Before pushing: `bash tools/prepush.sh` (repository check plus the full build; every function in `src/` must still
report OK).

## Quick start

Everything except splat runs under Linux or WSL (Ubuntu):

1. Packages: `sudo dpkg --add-architecture i386 && sudo apt update && sudo apt install libc6:i386 libstdc++6:i386
   zlib1g:i386 binutils-mips-linux-gnu python3`.
2. Compilers: Sony EE GCC 3.2 builds `3.2-ee-040921` (game code) and `3.2-ee-030926` (the libraries in `src/lib`),
   from the decomp.me compiler collection, unpacked side by side in `~/ee-toolchains/x040921` and
   `~/ee-toolchains/x030926` ([docs/build/toolchain.md](docs/build/toolchain.md)).
3. Split once: `python3 -m pip install "splat64[mips]"` then `python3 -m splat split config/SCUS_975.01.yaml`
   (writes `asm/`, which every tool reads).
4. Check one function quickly: `bash tools/check_one.sh src/m2c/0010/func_00100B24.c --diff` (seconds; shows your
   code next to retail). The full `bash tools/prepush.sh` compiles everything and takes about 20 minutes.

Working with others: fork, then send a pull request; pull often, since many files are added every day; say in the
project chat which functions or address range you are working on, so nobody does the same ones twice. A function
already in `src/` (including inside the combined files in `src/auto/`) is done. Common reasons an m2c draft is a few
instructions off, and how to fix them: [docs/contributing/workflow.md](docs/contributing/workflow.md).

Rules:

- A function counts as done only when its compiled bytes equal retail. Partial matches stay marked as non-matching.
- One function or a small related group per change; say how you checked it.
- Names and types follow [docs/contributing/style.md](docs/contributing/style.md). Guesses are marked as guesses.
