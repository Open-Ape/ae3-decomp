# Toolchain

The compilers are known. The executable was built with five releases of Sony's EE GCC: one for the game, the others for
the libraries that were linked in as finished objects.

| Compiler | Folder | Options | Used for | Functions |
|---|---|---|---|---:|
| EE GCC 3.2, `3.2-ee-040921` | `x040921` | `-Os -G0` | the game's own code | 24,786 |
| EE GCC 3.2, `3.2-ee-030926` | `x030926` | `-O2`, `-G0` or `-G8` | zlib, expat, Lua, newlib, libgcc, libstdc++, libsupc++, the Sg2 sound engine, the graphics packet library | 1,534 |
| EE GCC 2.9, `2.9-ee-991111` | `x2.9-991111` | `-O2 -G0` | most of the Sony SDK, the C library's string routines | 641 |
| EE GCC 2.96, `2.96-ee-001003-1` | `x2.96` | `-O2 -G0` | the SDPR2 sound layer, part of the SDK | 161 |
| EE GCC 2.9, `2.9-ee-991111-01` | `x2.9-991111-01` | `-O2 -G0` | four SDK sources | 5 |

The last column counts matched functions of NTSC-U by the compiler of their source; 8 more have sources for two of the
compilers. The first row includes about 400 library functions that match with the game's compiler as well. The PAL and
the Japanese version were built with the same compilers. A folder names its compiler in `build.compiler` and its options
in `build.flags`; without these files it is the first row.

All five come from the [compiler collection of decomp.me](https://github.com/decompme/compilers/releases/tag/compilers).
They are 32-bit Linux programs. How to install them: [building.md](building.md#4-the-compilers).

## How they were told apart

The executable itself names no compiler. Version strings such as `PsIIlibgraph3000` show Sony's SDK 3.0.x, and the
sections `.eh_frame` and `.jcr` point to GCC 3. The rest was found by compiling: a compiler counts as identified when it
gives the retail bytes and its neighbours do not.

**`-Os` for the game.** `NavMark_clearAll`, a loop over records of 0x70 bytes, comes out identical only with `-Os`: `-O2`
turns the multiplication into an addition per step, and `-O1` keeps a real call at the end. `-G0` fits as well: only 115
functions of the executable address data through `$gp`, and none of them is game code (98 in Sg2, 15 in expat, 2 in
Lua).

**`-fno-exceptions -fno-rtti` for the game.** In front of a table of virtual functions stand two words: an offset and the address of
the type information of the class. The second one is 0 in all 1,632 tables that the game's own functions store in an object. The PAL and the
Japanese version agree. Of 44 tables of the libraries, 43 have type information: the C++ library was built with it. The executable has no table of exception ranges
(`.gcc_except_table`), and its `.eh_frame` is empty. The code agrees: with exceptions, a destructor that also frees its object calls
`operator delete`; the game's destructors end with a jump to it, 4 bytes shorter (`Net_delete`, `NetLying_delete`). With the two options
the compiler makes the tables of `src/game/` itself, and they are the same as in the executable, both words in front included.
The files directly in `src/game/<area>/` are built with
`-Os -G0 -mno-check-zero-division -mvu0-use-vf1-vf31 -fno-exceptions -fno-rtti`; the folders beside them hold single
functions, most of them with other options.

**040921 for the game, 030926 for the libraries.** The two builds differ in small things. For a parameter of type
`unsigned char`, 040921 truncates the value again inside the function (`andi a2,a2,0xff`), 030926 trusts the caller. The
game's functions truncate (`enemy_MonkeyRobotMagazine_show`, `ScrollConsole_setShowFlag`, `motStream_setGallery`), the library functions do not (Lua's
`luaC_link`). Built with the wrong one of the two, functions of both groups stop matching.

**2.96 for SDPR2.** The sound layer at `0x003C6D9C`-`0x003CEF80` never fills the delay slot of a call: there is always
`jal; nop`, which no 3.2 build produces. It also keeps constants such as `1` in saved registers across calls. 2.96 does
both. The same holds for a part of the SDK (`src/lib/sdk/`).

**2.9-991111 for most of the SDK.** This code fills the delay slots of its calls and saves registers in slots of 16
bytes, where 2.96 uses 8. A comparison with `0xffffffff` stays `lui 0xffff; ori 0xffff`, where 2.96 writes `li -1`.
Eleven of the C library's string and memory routines belong here too. They match with the additional option `-fno-gcse`,
most of them also with `-malign-loops=2` (`src/lib/sdk/991111-no-gcse/`, `src/lib/sdk/991111-no-gcse-align2/`). Only
`strchr` and `strcmp` have a source that matches with 040921 and other options (`src/lib/sdk/040921-no-gcse-no-sched/`).

**2.9-991111-01 for four sources.** The two VU projection matrices contain the `nop`s that this revision puts behind a
division. GS image readback, the GS path wait and one timer conversion match with it as well (`src/lib/sdk/991111-01/`).

**`-G8` for small constants.** Lua, zlib, expat and Sg2 keep constants of up to 8 bytes in `.sdata`, the section for
data that is read through `$gp`. That needs `-G8`.

## Options that only serve a match

Some options are not a statement about the original build:

- About 1,000 functions of the game compiler (4 % of all) stand in folders with more GCC options, such as
  `-fforce-addr`, `-fno-schedule-insns` or `--param max-pending-list-length=N`. The options steer the compiler to the
  retail order of instructions where the source as we have it does not. They are a
  [matching device](../contributing/workflow.md#matching-devices).
- The folders with `-O2` outside `src/lib` hold functions that were matched that way; most of them do not match with
  `-Os`. 41 lie at addresses that an `-O2` object, aligned to 8 bytes, could not have, so `-O2` cannot be the original
  setting of all of them.
- `-mvu0-use-vf1-vf31` (`src/vu0*/`) makes the compiler's VU0 functions usable, and `-mno-check-zero-division`
  (`*_nzd*/`) leaves out the check after a division. Retail code shows both directly. The second one was set for the
  whole game: none of its 434 divisions has the check.
