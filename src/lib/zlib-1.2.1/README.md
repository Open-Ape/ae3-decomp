# zlib 1.2.1

The game contains zlib 1.2.1 (its copyright strings, "deflate 1.2.1" / "inflate 1.2.1", are in the executable). These
are the unmodified library sources from the official zlib repository (github.com/madler/zlib, tag v1.2.1), under the
zlib license (see the notice at the top of `zlib.h`). Compiled with EE GCC 3.2 and `-O2 -G8` (`build.flags`), the
functions listed in `config/symbol_addrs.txt` as zlib are byte-identical to the game's (found with
`tools/match_library.py`, checked by `tools/build.sh`). `gzopen` matched by coincidence at first (a 24-byte
wrapper with the same bytes as Lua's `expr`) and is not counted. The other functions here were not located in the game; they
may be unused by it, or built differently.

`example.c` and `minigzip.c` (test programs) are left out.
