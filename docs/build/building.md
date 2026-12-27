# Building

A build compiles every source and compares every function with the retail executable. No complete executable is linked
yet.

Everything runs on Linux. These steps start from a fresh 64-bit Ubuntu; on Windows use Ubuntu in WSL.

## 1. Packages

```
sudo dpkg --add-architecture i386
sudo apt update
sudo apt install git python3 python3-venv curl xz-utils libc6:i386 binutils-mips-linux-gnu
```

The compilers are 32-bit programs and need the 32-bit C library, `libc6:i386`. `binutils-mips-linux-gnu` is for the
`--diff` option of `tools/check_one.sh` and for the optional tools around objdiff and decomp-permuter; the build itself
runs without it.

## 2. The executable

Copy `SCUS_975.01` from your own disc into `baserom/` and check it:

```
git clone https://github.com/Open-Ape/ae3-decomp.git && cd ae3-decomp
cp /path/to/SCUS_975.01 baserom/
python3 tools/check_baserom.py
```

## 3. The split

[splat](https://github.com/ethteck/splat) disassembles the executable. The function list and the function sizes come
from its output, so use the version the project uses, 0.50.1. Current Ubuntu does not let `pip` install into the
system, so it goes into a virtual environment, here `.venv` in the repository:

```
python3 -m venv .venv
.venv/bin/pip install "splat64[mips]==0.50.1"
.venv/bin/python -m splat split config/SCUS_975.01.yaml
```

This takes one or two minutes and writes `asm/`, `assets/` and `linker/`, which Git ignores like everything else taken
from the game. All tools read `asm/`. Split again when `config/symbol_addrs.txt` gets a new function or another size.

## 4. The compilers

The executable was built with five releases of Sony's EE GCC ([toolchain.md](toolchain.md)). All are in the
[compiler collection of decomp.me](https://github.com/decompme/compilers/releases/tag/compilers). Each one goes into a
folder of its own in `~/ee-toolchains`, so that `bin/ee-gcc` lies directly in it:

| Folder | Archive | Used for |
|---|---|---|
| `x040921` | `ee-gcc3.2-040921.tar.xz` | the game's own code |
| `x030926` | `ee-gcc3.2-030926.tar.gz` | zlib, expat, Lua, newlib, GCC's own libraries, the Sg2 sound engine, the graphics packet library |
| `x2.96` | `ee-gcc2.96.tar.xz` | the SDPR2 sound layer and part of the Sony SDK |
| `x2.9-991111` | `ee-gcc2.9-991111.tar.xz` | most of the Sony SDK, the C library's string routines |
| `x2.9-991111-01` | `ee-gcc2.9-991111-01.tar.xz` | four SDK sources, among them the VU projection matrices |

```
get() {
  mkdir -p ~/ee-toolchains/$1
  curl -L https://github.com/decompme/compilers/releases/download/compilers/$2 -o /tmp/$2
  tar xf /tmp/$2 -C ~/ee-toolchains/$1
}
get x040921 ee-gcc3.2-040921.tar.xz
get x030926 ee-gcc3.2-030926.tar.gz
get x2.96 ee-gcc2.96.tar.xz
get x2.9-991111 ee-gcc2.9-991111.tar.xz
get x2.9-991111-01 ee-gcc2.9-991111-01.tar.xz
```

`x040921` alone is enough to check the game's own code with `tools/check_one.sh`; the full build needs all five. If the
collection lies somewhere else, set `EE_GCC_DIR` to the `x040921` folder: the others are looked up next to it.

## 5. Build

```
bash tools/build.sh
python3 tools/progress.py --complete
```

`tools/build.sh` compiles every C and C++ file under `src/` and compares the objects with the executable. A first build
takes a few minutes on a machine with many processor cores. `JOBS=16 bash tools/build.sh` compiles 16 files at the same
time; without `JOBS`, half of the processors are used. The build ends with the numbers of `tools/progress.py`.
`--complete` lists every function that is neither matched nor known assembly, and fails if there is one.

- The options are `-Os -G0`, or those in the `build.flags` file of the source's folder. `build.compiler` names another
  compiler folder, `build.assembler` another folder to take the assembler from, and `build.skip` files that are only
  included by others ([src/README.md](../../src/README.md)).
- Objects go to `build/obj/`, the names of the matched functions to `build/matched.txt`.
- Sources are copied to a temporary Linux folder first, because the 32-bit compilers cannot read files on Windows
  drives.
- An object is named after its source, so two sources cannot have the same file name (`tools/stage_sources.py` stops the
  build). Below `src/game/` the folders belong to the name of the object, because the original has a `create` in three
  areas: `src/game/bosses/create.cpp` becomes `build/obj/bosses.create.o`.

What is compared, and when a function counts as matched:
[workflow.md](../contributing/workflow.md#what-counts-as-a-match).

## Check one file

```
bash tools/check_one.sh src/m2c/003A/I3dCollisionData_findKey.c --diff
```

This compiles one file in a temporary folder and compares it, which takes a few seconds. It does not touch the results
of the full build, so several can run at once. `--diff` shows each function that differs next to the retail code. The
report looks like this:

```
I3dCollisionData_findKey: 128 bytes, 1 relocated fields, 0 unresolved: OK (matches)
```

## All versions

The PAL and the Japanese version are built from the same sources. Each needs its own executable and its own split:
[versions.md](versions.md). `bash tools/prepush.sh` runs the repository check and then builds NTSC-U and every other
version that is set up. Run it before a pull request.
