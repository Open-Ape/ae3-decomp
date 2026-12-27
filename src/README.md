# Source layout

Matched code only: every function here that has an address in the game compiles to the retail bytes, in every version
of the game that has it (`tools/build.sh` checks this). zlib's own `crc32` is the one exception: the game has another
function of that name (`game/system/game_crc32.cpp`). The sources also produce functions that are not compared, because
the game has no copy of them or none that is identified: extra constructor and destructor copies that g++ writes,
templates, and library functions that the game does not use.

## Folders

| Folder | What is in it |
|---|---|
| `game/<area>/` | The game's own source files, as far as they are together again: one file for each file of the original, in readable C++ ([docs/game/files.md](../docs/game/files.md)). Its headers are in `include/game/<area>/`. A folder with the name of a file holds the functions of that file that match only with another option or as C |
| `m2c/` | Mostly C. Most files started as m2c drafts and hold one function |
| `cpp/` | C++: classes, constructors and destructors (`tools/cpp_dtors.py`), libstdc++ templates, pointer-to-member calls |
| `vu0/` | C and C++ with VU0 macro code, built with `-mvu0-use-vf1-vf31`; see its README and docs/contributing/vu0_and_128bit.md |
| `m2c_<options>/`, `cpp_<options>/`, `vu0_<options>/` | The same three kinds, built with other options than the rest (next section) |
| `auto/` | The simplest functions (empty, return a constant, read or write one field), first written by `tools/gen_trivial.py`; many functions per file |
| `jp/` | Functions that only the Japanese version has (three more stand in `game/bosses/red.cpp`) |
| `asm/` | Assembly, only for functions that were assembly in the original program (28) |
| `lib/` | The libraries inside the game (last section) |

Below `m2c*/`, `cpp*/` and `vu0*/`, a folder named by four hex digits holds the functions whose address starts with them
(0x0045xxxx in `0045/`); a file with several functions is normally in the folder of its first one. In `jp/` it is the
Japanese address. A few folders are named after their content instead (`cpp/circular_list/`).

## Compiler options

Most of the game was built with `-Os -G0` and EE GCC 3.2, build 040921 (`x040921`); that is the default. A folder
changes it with these files: `build.flags` holds its options, `build.compiler` names another compiler and
`build.assembler` another assembler. `build.skip` lists files that are not compiled: other
files include them, or they are not in the game. The name of an option
folder says which options differ:

| In the name | Option |
|---|---|
| `o2`, `o1` | `-O2` or `-O1` in place of `-Os`. Parts of the game were built with `-O2`, see `m2c_o2/README.md` |
| `nzd` | `-mno-check-zero-division`: the game's divisions there have no `break 7` after them |
| `no_sibcall` | `-fno-optimize-sibling-calls`; also a folder inside `m2c/`, `cpp/` and `vu0/` |
| `max_pending_list_length_N`, `max_delay_slot_live_search_0` | `--param max-pending-list-length=N`, `--param max-delay-slot-live-search=0` |
| any other | the GCC option with underscores: `m2c_fno_schedule_insns/` is `-fno-schedule-insns`, `vu0_fforce_addr/` is `-fforce-addr` |

A few folders that are named after their content have a `build.flags` too (`m2c/cinema_titles/`,
`cpp/packed_name_lookup/`). The functions in an option folder match only with its options, except for about 100 files
that also match without them, nearly all of them in the `-O2` folders. `-O2` and `-mno-check-zero-division` show in the
game's code. The other options say how the code can be reproduced, not that the original was built with them.

## Files and names

- A file is named after its function (`I3dCollisionData_findKey.c`), or after what it does when it holds several functions
  (`ape_throw_play.cpp`). No two sources have the same name: the build names an object after its
  source alone, and `tools/stage_sources.py` and `tools/check_repo.py` refuse a second one. Only below `game/` the folders
  belong to the name of the object, because the original has a `create` in three areas.
- `tools/build.sh` fails when two files define the same function. Some functions have a second source under
  another name or in a library template (the build prints how many). They count once.
- The names of all functions are in config/symbol_addrs.txt; those of the functions that only the Japanese version has are
  in config/SCPS_150.96.symbol_addrs.txt. Data without a name carries its NTSC-U address (`D_XXXXXXXX`), in every version.
  With a tag it belongs to one version and carries its address there (`D_JP_006BD440`, `D_PAL_006F7860`).
- Methods of game objects are called `<Class>_<method>` ([style.md](../docs/contributing/style.md#names)).
- The encoded C++ names (constructors, destructors, tables of virtual functions) are mapped to addresses in
  config/cpp_symbols*.txt, which only the comparison tools read. A constructor or destructor that the game holds in two
  or three copies (`C2`/`C1`, `D2`/`D1`/`D0`) is written once as a class member; those files list each copy.
- One file serves all versions of the game. Lines that differ stand in `#ifdef VERSION_SCES_53642` (PAL) or
  `#ifdef VERSION_SCPS_15096` (NTSC-J), see docs/build/versions.md. The files in `jp/` have their whole content inside
  the second one.
- A comment `matching device` marks a statement that only steers the compiler to the retail code
  (docs/contributing/vu0_and_128bit.md). About 4,500 of the 11,600 files still have m2c's placeholder types and macros
  (`M2C_UNK`, `M2C_FIELD`, include/m2c_macros.h).

## Libraries

| Folder in `lib/` | What it is | Compiler and options |
|---|---|---|
| `zlib-1.2.1/`, `lua-5.0/`, `expat-1.95.8/` | The original sources of these libraries | 3.2 (030926), `-O2 -G8` |
| `newlib-2002-04/` | The C library, from newlib's original sources | 3.2 (030926), `-O2` |
| `libgcc-3.2/`, `libsupcxx-3.2/`, `libstdcxx-3.2/` | GCC's runtime libraries, mostly from GCC's original sources. The last one also has the containers that the game's own code instantiates | 3.2 (030926), `-O2`; the containers 3.2 (040921), `-Os` |
| `libc/` | Parts of newlib and libgcc, reconstructed | 3.2 (030926), `-O2` |
| `graphics/` | GS and DMA packet library, reconstructed | 3.2 (030926), `-O2` |
| `sdk/` | Sony SDK libraries and the string routines of the C library, reconstructed | 2.9-991111 and 2.96, `-O2`; see its README |
| `sdpr2/` | SDPR2 sound layer, reconstructed | 2.96, `-O2` |
| `sg2/` | Sg2 sound engine, reconstructed | 3.2 (030926), `-O2 -G8` |

Each folder has a README with the details.
