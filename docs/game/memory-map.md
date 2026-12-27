# Memory map of the executable

`SCUS_975.01` is one ELF loaded at `0x00100000`. Its code section `.text` runs from `0x00100000` to `0x00628258`
(5.2 MB). The other sections (`.vutext` VU microcode, `.ctors` / `.dtors`, `.data`, `.rodata`, `.sdata`, `.sbss`,
`.bss`) follow; their addresses are in `config/SCUS_975.01.yaml`. The PAL and the Japanese executable have the same
layout at other addresses ([below](#the-other-versions)).

## Regions of `.text`

Measured from the split (27,163 functions), the names of the libraries and the 811 Sony SDK functions identified by
their code (`tools/name_sdk_functions.py`).

| Range | Functions | Code | What it is |
|---|---|---|---|
| `0x00100000`-`0x003C4A78` | 13,013 | 2.8 MB | Game code, up to `0x003A6CEC`; then a packet library for the graphics chip, built with `-O2` |
| `0x003C4A78`-`0x003C6D9C` | 50 | 9 KB | Sony SDK: `libscf` (system settings), `libcdvd` (disc access) |
| `0x003C6D9C`-`0x00403C10` | 1,179 | 241 KB | Libraries that are not part of the SDK, see the next table |
| `0x00403C10`-`0x00441ED0` | 1,259 | 247 KB | Sony SDK and C/C++ libraries, in link order: `libgraph`, `libpad2`, `libvib`, `libvu0`, `libdbc`, `libspu2m`, `libmpeg`, `libipu`, `libdma`, `libmc`, then libstdc++ and libsupc++ (from about `0x00415700`), the C library newlib with `libm` and `libgcc` (from about `0x0041D2F8`), and `libkernl` (from `0x004356C0`, first all kernel calls in the order of their numbers) |
| `0x00441ED0`-`0x00628258` | 11,662 | 1.9 MB | Functions that several source files can have: inline functions, functions written inside classes, templates. The linker keeps the first copy of each and puts them behind everything else. From `0x00619D70` they belong to the C++ library. Which file of the game each came from: [files.md](files.md) |

The libraries between the two SDK parts:

| Range | Functions | What it is |
|---|---|---|
| `0x003C6D9C`-`0x003CEF80` | 105 | "SDPR2", a sound and driver layer that names itself in its messages; no public source; built with EE GCC 2.96 (`src/lib/sdpr2/`) |
| `0x003CEF80`-`0x003CF2C8` | 5 | Not a library: a parser for boot arguments and its helpers (`src/m2c_o2/003C/`) |
| `0x003CF2C8`-`0x003D62E8` | 64 | zlib 1.2.1 (`src/lib/zlib-1.2.1/`) |
| `0x003D62E8`-`0x003E5480` | 261 | expat 1.95.8, the XML parser (`src/lib/expat-1.95.8/`) |
| `0x003E5480`-`0x003F6118` | 399 | the Lua 5.0 core (`src/lib/lua-5.0/`), with single-precision numbers |
| `0x003F6118`-`0x00403C10` | 345 | "Sg2", a sound engine: music sequencer, sound effects, ADPCM streaming; no public source (`src/lib/sg2/`) |

The libraries were built with `-O2`. 98 of the executable's 115 functions that use small data (`$gp`) are in Sg2, the
rest in expat and Lua.

The game runs part of its logic in Lua 5.0 scripts: the Lua core is linked in, while Lua's own standard libraries
(`src/lib` of the Lua release) did not match, so the game most likely uses its own bindings. It also parses XML with
expat. Lua numbers are `float`, not Lua's default `double` (the PS2's FPU is single precision). Built with
`-DLUA_NUMBER=float`, all 399 functions in the Lua range match from Lua's own source with three small changes
(`src/lib/lua-5.0/README.md`). zlib's calls to `crc32` go
to `0x00101460`, in the game code, which is not zlib's `crc32`: the game defines its own, and the linker used that one
(`src/game/system/game_crc32.cpp`). The game supplies its own `free` (`0x001015D0`) too, which zlib's `zcfree` calls. The
sound layers "SDPR2" and "Sg2" name some of their functions in their debug messages; 22 Sg2 functions are named that way
(`Sg2MemInit`, `Sg2ExStAdpcmPlay`, `sh_alloc`, ...).

## The other versions

| First function of | NTSC-U | PAL | NTSC-J |
|---|---|---|---|
| the game code | `0x00100000` | `0x00100000` | `0x00100000` |
| `libscf` | `0x003C4A78` | `0x003C4D40` | `0x003BBB78` |
| SDPR2 | `0x003C6DA0` | `0x003C7068` | `0x003BDEA0` |
| zlib | `0x003CF2C8` | `0x003CF590` | `0x003C6080` |
| expat | `0x003D62E8` | `0x003D65B0` | `0x003CD0A0` |
| Lua | `0x003E5480` | `0x003E5748` | `0x003DC238` |
| Sg2 | `0x003F6118` | `0x003F63E0` | `0x003ECED0` |
| `libgraph` | `0x00403C10` | `0x00403ED8` | `0x003FA9C8` |
| the second group | `0x00441ED0` | `0x00442190` | `0x00438C90` |
| End of `.text` | `0x00628258` | `0x006285A8` | `0x00618660` |

The libraries are the same in all versions. They lie elsewhere because the game code in front of them has another size:
in the Japanese version the first group is 36 KB smaller, the second 26 KB. The five functions between SDPR2 and zlib
are missing there.

## How the names were found

- Sony SDK and C library functions: code hash against PS2Recomp's symbol database; ambiguous names and matches under
  64 bytes are not used (see `docs/contributing/style.md`).
- Open-source libraries the game contains (zlib, Lua, expat, newlib, libgcc, libstdc++, libsupc++):
  `tools/match_library.py` compiles the original source and finds each function in the game; the matches are built from
  that source in `src/lib/`.
- Everything else got its name from what the code does, who calls it and the texts it uses. The reason stands behind the
  name in `config/symbol_addrs.txt`.
