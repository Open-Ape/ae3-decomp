# zlib 1.2.1

The game contains zlib 1.2.1 (its copyright strings, "deflate 1.2.1" / "inflate 1.2.1", are in the executable). These
are the unmodified library sources from the official zlib repository (github.com/madler/zlib, tag v1.2.1), under the
zlib license (see the notice at the top of `zlib.h`). Compiled with EE GCC 3.2 build 030926 (`build.compiler`) and
`-O2 -G8` (`build.flags`), the functions listed in `config/symbol_addrs.txt` as zlib are byte-identical to the game's
(found with `tools/match_library.py`, checked by `tools/build.sh`).

All 64 functions in the game's zlib block (0x003CF2C8-0x003D62E8) match from these files. The rest of the library is
not in the game and is not built (`build.skip`): `gzio.c`, `infback.c`, `uncompr.c` and `crc32.c`. The game has a
`crc32` of its own (`src/game/system/game_crc32.cpp`), which zlib's code calls.

`example.c` and `minigzip.c` (test programs) are left out.
