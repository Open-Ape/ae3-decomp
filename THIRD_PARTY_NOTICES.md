# Third-party notices

This file lists what the repository holds from other projects, and the tools of others that it works with. Files from
other projects keep their own licenses. The notice in each file is what counts.

## The game

Ape Escape 3 is a game by Sony Computer Entertainment. Code reconstructed from the retail executables, which also
contain parts of Sony's SDK, belongs to its copyright holders. The game's binaries and data are not included in this
repository.

## Libraries that the game contains

Their original sources are here because they compile to the game's code. The changes are listed.

- **[zlib](https://github.com/madler/zlib) 1.2.1** by Jean-loup Gailly and Mark Adler, in `src/lib/zlib-1.2.1/`: zlib
  license, notice in `zlib.h`. The library sources are unmodified.
- **[Lua](https://www.lua.org) 5.0** by Tecgraf, PUC-Rio, in `src/lib/lua-5.0/`: MIT license, see `COPYRIGHT` there.
  The core sources with three changes, as in the game's build: the width of `Instruction` in `llimits.h`,
  `LUA_MINSTACK` in `lua.h`, and a count of the allocated bytes in `lmem.c`. Each is marked `ae3-decomp:`.
- **[expat](https://github.com/libexpat/libexpat) 1.95.8** by the Thai Open Source Software Center, Clark Cooper and
  the expat maintainers, in `src/lib/expat-1.95.8/`: MIT license, see `COPYING` there. The library sources with one
  change: five tables in `xmltok.c` are no longer `static`. `expat_config.h` is written for this project.
- **[newlib](https://sourceware.org/newlib/)**, state of April 1, 2002, in `src/lib/newlib-2002-04/`, with its headers
  in `include/newlib/`: several permissive licenses, see `COPYING.NEWLIB` there and the notice in each file. The files
  are unmodified; `sys/reent.h` is the version of February 2002. Seven small files are written for this project: they
  build single parts of newlib's files, as its Makefiles do, or repeat them (`callocr.c`, `freer.c`, `reallocr.c`,
  `mprec_log10.c`, `strtodf.c`, `setlocale_r.c`, `vfiprintf.c`).
- **[GCC](https://gcc.gnu.org)'s runtime libraries** by the Free Software Foundation: GNU General Public License,
  version 2 or later. Most files, but not all, carry an exception: linking them into a program does not by itself put
  that program under the GPL. The text is at the top of each file.
  - **libgcc** of GCC 3.2, in `src/lib/libgcc-3.2/`. `fp-bit.c` has a rounding test from GCC 3.3 added, marked
    `ae3-decomp:`. `fp-bit-3.3.c` and `fp-bit-3.3.h` are GCC 3.3's `fp-bit.c` and `fp-bit.h`. `tconfig.h` and the
    one-function files that include `libgcc2.c` and `fp-bit.c` are written for this project. `include/gcc/` holds
    reduced versions of four of GCC's headers.
  - **libsupc++** of GCC 3.2, in `src/lib/libsupcxx-3.2/`. Unmodified, except for `eh_personality.cpp`: it comes from
    the earlier revision `1bc59af5` ([gcc-mirror](https://github.com/gcc-mirror/gcc)) and is adapted.
  - **libstdc++** of GCC 3.2, in `src/lib/libstdcxx-3.2/` and `include/libstdcxx/`. Four sources are unmodified, and so
    are the headers except for `basic_ios.h`, `ios_base.h`, `cpu_limits.h`, `sstream`, `unwind-pe.h` (one function has
    another name) and those that GCC's build generates (`c++config.h`, `gthr*.h`). The headers in
    `include/libstdcxx-ee-file/`, `-ee-locale/`, `-ee-stream/`, `-ee-string/` and `ee-file/basic_file_stdio.cpp` come
    from the revisions `1bc59af5` and `c7bbe0c4` and are adapted to the library in the game. The other sources in the
    folder are written for this project and use these headers or repeat parts of them. Many headers also carry the permissive notices of Hewlett-Packard and Silicon Graphics, and
    `boost_concept_check.h` carries that of Jeremy Siek (Boost).

The game's memory allocator (`src/game/system/dlmalloc_heap.c`) is Doug Lea's
[malloc](http://gee.cs.oswego.edu/dl/html/malloc.html), version 2.7, which is in the public domain. It is reconstructed
from the game, with the names of the original source.

Some other sources repeat small parts of newlib, libgcc and libstdc++, where the game's copy of a function does not
come from the unchanged file (for example in `src/lib/libc/` and the container templates in `src/cpp/`). The licenses
above apply to those parts.

## Code adapted from another project

- **[PS2SDK](https://github.com/ps2dev/ps2sdk)** by the PS2DEV project (Gustavo Scotti, Marcus R. Brown and others), in
  `src/lib/sdk/ps2sdk/`: Academic Free License 2.0, see `LICENSE` there. Three files adapt routines from its
  `sifrpc.c`, `glue.c` and `timer.c` (revision `e228ff7b`). The game was linked with Sony's own SDK; these routines
  compile to the same code.

## Files that come from tools

- [splat](https://github.com/ethteck/splat) (MIT) splits the executables. `include/include_asm.h`, `include/labels.inc`
  and `include/macro.inc` are helper files it generates.
- [m2c](https://github.com/matt-kempster/m2c) (GPL-3.0) drafted much of the C from the assembly (`tools/m2c_batch.py`,
  `tools/ae3_m2c.py`). `include/m2c_macros.h` is copied from it, with one type added. m2c itself is not included; it is
  cloned into `toolchain/`, which Git ignores.

## Used, but not included

- The compilers, five releases of Sony's EE GCC, come from decomp.me's [compiler
  collection](https://github.com/decompme/compilers/releases/tag/compilers). Everyone installs them outside the
  repository ([docs/build/building.md](docs/build/building.md)).
- [PS2Recomp](https://github.com/ran-j/PS2Recomp) (GPL-3.0): `tools/name_sdk_functions.py` identifies functions of the
  Sony SDK and the C library by their code. It reads the symbol database from a PS2Recomp checkout.
- [decomp-permuter](https://github.com/simonlindholm/decomp-permuter) (MIT) searches source variations for near misses
  (`tools/permute_setup.py`, `tools/permute_run.sh`, `tools/permute_collect.py`).
- [objdiff](https://github.com/encounter/objdiff) (MIT or Apache-2.0) shows a function next to the retail code and
  makes the progress reports (`tools/objdiff_setup.py`, `tools/upload_report.sh`).
