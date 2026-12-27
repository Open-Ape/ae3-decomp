# Lua 5.0

The game contains Lua 5.0 (its "Lua 5.0 Copyright (C) 1994-2003 Tecgraf, PUC-Rio" banner is in the executable). These
are the core sources of the official Lua 5.0 release (lua.org, `lua-5.0.tar.gz`; `src/*.c`, `src/*.h` and
`include/*.h` in one folder), under the MIT license (see `COPYRIGHT`). Compiled with EE GCC 3.2 build 030926
(`build.compiler`) and `-O2 -G8 -ffast-math -DLUA_NUMBER=float` (`build.flags`: the game's Lua uses
single-precision numbers; `-ffast-math`: see below), the functions listed in `config/symbol_addrs.txt` as Lua are
byte-identical to the game's (found with `tools/match_library.py`, checked by `tools/build.sh`). That is all 399
functions in the game's Lua block (0x003E5480-0x003F6118).

Left out: `ltests.c` (internal tests) and the standard libraries in `src/lib`, which do not match the game, also with
`float` numbers (it most likely uses its own bindings instead).

Three places differ from the release, as they did in the game's build. In `lua.h`, `LUA_MINSTACK` (the stack a C
function is guaranteed) is 40 instead of 20: the game's `stack_init` allocates 2 × 40 + 5 slots and gives the first
C function 40; with it, 4 more functions match and none is lost. In `llimits.h`, `Instruction` (a Lua virtual
machine instruction) is `unsigned int` instead of `unsigned long`. EE GCC's `long` is 64 bits, and the game's code
handles instructions as 32-bit values; with the change, 24 more functions are identical to the game's and none
that matched before is lost, while making `long` itself 32 bits (`-mlong32`, or `lu_mem` as `unsigned int`) breaks
dozens of others. In `lmem.c`, the game counts the bytes Lua has allocated:
after each `l_realloc` it adds the size change to a global `int`, and a small function right after `luaM_growaux`
returns it. Their original names are unknown: the variable is named after its address (`D_0072C600`),
the function after what it does
(`luaMem_getAllocatedBytes`). The counter is read through `$gp`, and the short strings, the 8-byte `luaO_nilobject` and the pointer
tables of up to 8 bytes lie in `.sdata`: Lua was built with `-G8`. Every change is marked `ae3-decomp:` in its file.

The game's float divisions load the divisor before the dividend (`OP_DIV` in `luaV_execute`, and `Arith`): that is
`-ffast-math`, with which the release's `lvm.c` is identical to the game's unchanged, and nothing that matched without
it is lost. It needs `include/libc/limits.h` to give `long` its EE size (64 bits): `lu_mem` is `unsigned long`, and
with a 32-bit `ULONG_MAX` the `MAX_LUMEM` test in `lua_setgcthreshold` compiles differently.
