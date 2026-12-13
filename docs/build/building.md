# Building

Status: the baserom check, the split and per-function comparison work. Linking a whole executable does not exist yet.

1. `python3 tools/check_baserom.py`
2. Install splat (`python3 -m pip install "splat64[mips]"`, tested with 0.50.1) and split from the repository root:
   `python3 -m splat split config/SCUS_975.01.yaml` (about two minutes). It writes `asm/` and `linker/`, which are
   ignored by git. The first run found about 25,000 functions in `.text` and suggested about 200 file boundaries
   from jump tables in `.rodata`.
3. Install the compiler (Linux or WSL), see [toolchain.md](toolchain.md): unpack EE GCC 3.2 to
   `~/ee-toolchains/x040921` (or set `EE_GCC_DIR`), and the 030926 build next to it in `~/ee-toolchains/x030926`
   (the libraries in `src/lib` name it in their `build.compiler` file), and EE GCC 2.96 in `~/ee-toolchains/x2.96` for the
   SDPR2 sound layer and the Sony SDK (`src/lib/sdpr2`, `src/lib/sdk`), and EE GCC 2.9-991111 in
   `~/ee-toolchains/x2.9-991111` for the older SDK objects (`src/lib/sdk/991111`). Install EE GCC revision `2.9-ee-991111-01` in
   `~/ee-toolchains/x2.9-991111-01` for the VU projection routines. Under WSL on 64-bit Ubuntu it needs
   `sudo dpkg --add-architecture i386 && sudo apt install libc6:i386 libstdc++6:i386 zlib1g:i386`.
4. `bash tools/build.sh` compiles every C/C++ file under `src/` with `-Os -G0` (override with `CFLAGS`) and runs
   `tools/compare_obj.py` on each object: every function named `func_XXXXXXXX` is compared byte for byte with
   retail at that address. Fields the linker fills in (call targets, `%hi`/`%lo` address halves, `$gp` offsets,
   branches to other functions) are computed the way the linker would, because every symbol is named after its
   retail address (`func_XXXXXXXX`, `D_XXXXXXXX`), and compared too; only references that cannot be placed (data in
   the object's own sections) stay masked and are reported as "unresolved". A function also has to be exactly as
   long as the original (alignment padding after it excepted): a shorter version that matches only the start of
   the original is reported as `DIFFERS (size)`. Sources are staged in a Linux temporary directory because the 32-bit compiler cannot
   read files on Windows drives. Functions reported OK are listed in `build/matched.txt`, and the run ends with
   `tools/progress.py`: matched functions and code bytes out of everything splat found.
