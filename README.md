<p align="center"><img src="docs/images/open-ape-logo.png" alt="Open-Ape" width="160"></p>

<h1 align="center">ae3-decomp</h1>

<p align="center">
<a href="https://bytematch.dev/Open-Ape/ae3-decomp/SCUS_975.01"><img src="https://bytematch.dev/Open-Ape/ae3-decomp.svg?mode=shield&label=NTSC-U&measure=matched_code_percent&version=SCUS_975.01" alt="NTSC-U: matched code"></a>
<a href="https://bytematch.dev/Open-Ape/ae3-decomp/SCES_536.42"><img src="https://bytematch.dev/Open-Ape/ae3-decomp.svg?mode=shield&label=PAL&measure=matched_code_percent&version=SCES_536.42" alt="PAL: matched code"></a>
<a href="https://bytematch.dev/Open-Ape/ae3-decomp/SCPS_150.96"><img src="https://bytematch.dev/Open-Ape/ae3-decomp.svg?mode=shield&label=NTSC-J&measure=matched_code_percent&version=SCPS_150.96" alt="NTSC-J: matched code"></a>
<a href="#names"><img src="https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FOpen-Ape%2Fae3-decomp%2Fmain%2Fdocs%2Fprogress%2Fnames.json" alt="Functions with a real name"></a>
<a href="https://github.com/Open-Ape/ae3-decomp/actions/workflows/check.yml"><img src="https://github.com/Open-Ape/ae3-decomp/actions/workflows/check.yml/badge.svg" alt="Repository check"></a>
<a href="https://discord.gg/NeUzz78wzC"><img src="https://img.shields.io/badge/Discord-join%20us-5865F2?logo=discord&logoColor=white" alt="Discord"></a>
</p>

[Open-Ape](https://github.com/Open-Ape) maintains this matching decompilation of **Ape Escape 3** for PlayStation 2.
We compare each function built from our C, C++ and assembly sources with the corresponding code on the American,
European and Japanese (*Saru! Get You! 3*) discs. The build doesn't link a complete PS2 executable.

To play on PC, see [ae3-port](https://github.com/Open-Ape/ae3-port). It uses the code from this project with
a native PC renderer.

If you've ever swung the net too early, look at [how the Monkey Net works](docs/game/gadgets/net.md).
The game looks for a target when you start the swing. If it finds none, the swing will miss even if a monkey
runs under the net on the way down. You can follow `hasTarget` from `NetCatch::findMonkeys` to
`NetCatch::updateApproach` in [net.h](include/game/gadgets/net.h).

> **Warning.** This repository contains no game data, executables, disc images or proprietary toolchains. You need your
> own copy of the game. Read [LEGAL.md](LEGAL.md) before contributing.

## Status

All three releases match at the function level. A match requires the exact length and bytes, including the
addresses of calls and data after relocation. The [checker](docs/contributing/workflow.md#what-counts-as-a-match)
also compares the strings, constants and jump tables defined by the source. A single unresolved field rules
out a match.

| Version | Executable | Functions matched | Code bytes matched |
|---|---|---|---|
| NTSC-U | `SCUS_975.01` | 27,163 of 27,163 (100.00 %) | 100.00 % |
| PAL | `SCES_536.42` | 27,163 of 27,163 (100.00 %) | 100.00 % |
| NTSC-J | `SCPS_150.96` | 26,985 of 26,985 (100.00 %) | 100.00 % |

### Names

Every function has a name. Some names come from the game or a library's source code. We chose others
based on what the function does. [The symbol list](config/symbol_addrs.txt) records the evidence for those
choices. A byte match can't tell us whether we chose the right name.

<picture>
<source media="(prefers-color-scheme: dark)" srcset="docs/progress/names-dark.svg">
<img src="docs/progress/names-light.svg" width="680" alt="How many functions have a real name: all, the game's own code, the libraries, and each area of the game">
</picture>

[The class list](docs/game/classes.md) explains how we identified 310 class names in the game.
If you spot a mistake, see [how to suggest a name](docs/contributing/style.md#names).

The executable gives us enough clues to group functions into [486 likely source files](docs/game/files.md).
We don't know their original filenames. We're regrouping the functions in [src/game/](src/game/). For instance,
[net.cpp](src/game/gadgets/net.cpp) chooses the swing based on the player's stance.
[NetCatch_playSwing.cpp](src/game/gadgets/net/NetCatch_playSwing.cpp) sets the timing of the animation.

The [readability table](tools/readability.py) excludes libraries and code unique to Japan. A function counts
as named when it has a name without a placeholder address. The last two rows count occurrences in the source.
Many arguments, variables and structure fields still have temporary names.

<!-- readability -->
| The game's own code | Now | Of | Share |
|---|---:|---:|---:|
| Functions with a real name | 23,250 | 23,250 | 100.0 % |
| Files of the original that are together again | 167 | 486 | 34.4 % |
| Functions in these files | 10,324 | 23,250 | 44.4 % |
| C++ classes with a real name | 1,236 | 1,251 | 98.8 % |
| Placeholders of the decompiler that are left | 72,199 |  |  |
| Matching devices that are left | 11,235 |  |  |
<!-- /readability -->

### What the numbers mean

The **Code bytes matched** column covers the functions in each executable's `.text` section. The sources refer to game
tables, models, text and VU microcode by address. The [roadmap](docs/ROADMAP.md) covers the remaining
work on data, types and linking.

The totals include [192 functions originally written in assembly](config/original_asm.txt). We keep 28 of
them (5,524 bytes) in [src/asm/](src/asm/), including MPEG motion compensation, program entry and thread
switching. The other 164 are C wrappers around assembly instructions, mostly kernel calls. The build rejects
standalone assembly sources for functions outside that list.

A *matching device* helps the compiler reproduce a particular instruction sequence. For example, a register
pin tells GCC which register to use. About 2,800 of 11,600 source files mark these devices, and about 1,000
functions need extra compiler options for their folder. Some [vector routines](docs/contributing/vu0_and_128bit.md)
use an inline assembly block. See [the source guide](src/README.md) for details.

Most game code uses Sony's EE GCC 3.2 at `-Os`. The libraries use [four other EE GCC releases](docs/build/toolchain.md).
We build Lua 5.0 (399 functions), expat 1.95.8 (261), newlib (161), zlib 1.2.1 (64) and GCC's libgcc, libsupc++
and libstdc++ from their published sources in `src/lib/`.

After a build, run `python3 tools/progress.py --complete` to check coverage. [ByteMatch](https://bytematch.dev/Open-Ape/ae3-decomp)
tracks all three releases using [objdiff](https://github.com/encounter/objdiff).

## Supported versions

| Boot executable | Region | Built | Notes |
|---|---|---|---|
| `SCUS_975.01` | NTSC-U (America) | 2005-12-16 | Primary version: names carry its addresses |
| `SCES_536.42` | PAL (En, Fr, De, Es, It) | 2006-02-21 | The same code at other addresses, except for 17 functions |
| `SCPS_150.96` | NTSC-J (Japan, Asia) | 2005-06-21 | Half a year older; 96 % of its functions are the same as in NTSC-U |

Expected SHA-1 of the executables:

```
475f5225b1be4890e114063ece0578baa3dce89d  SCUS_975.01
1820c036efc563dc05a69f142f99cbfa2a44d54d  SCES_536.42
07a3711c8a7785b663c6094ffe32371ee659410e  SCPS_150.96
```

Some [regional differences](docs/build/versions.md) affect play. In [`NinjaWallRun::run`](include/game/player/ninja.h),
the Japanese version counts down the frames left in a wall run. The later versions check whether the ninja has
moved 200 units horizontally from the starting point.

## Setup

Use Linux or Ubuntu in WSL. The [build guide](docs/build/building.md) lists the packages and compilers to install.
A full build needs five releases of Sony's EE GCC. With just `x040921` you can
[check one game source file](docs/build/building.md#check-one-file) after the split.

```
git clone https://github.com/Open-Ape/ae3-decomp.git && cd ae3-decomp
cp /path/to/SCUS_975.01 baserom/                          # the executable from your own disc
python3 tools/check_baserom.py                            # checks the SHA-1
sudo apt update && sudo apt install python3-venv          # Ubuntu does not let pip install into the system
python3 -m venv .venv
.venv/bin/pip install "splat64[mips]==0.50.1"
.venv/bin/python -m splat split config/SCUS_975.01.yaml   # disassembly into asm/ (not committed)
bash tools/build.sh                                       # compiles src/ and compares every function
```

## Contributing

Start with [CONTRIBUTING.md](CONTRIBUTING.md). The [roadmap](docs/ROADMAP.md) lists work on types, headers
and data. See the [documentation index](docs/README.md) or ask on [Discord](https://discord.gg/NeUzz78wzC).
Keep the build matching retail. Never commit game images, extracted data, disassembly or proprietary compilers.

## Related projects and credits

- [reape3](https://github.com/Open-Ape/reape3), also part of Open-Ape: an experimental static recompilation that runs
  the game's original program on a model of the console. It is used as a research tool; the port does not build on
  it.
- [OpenRAC](https://github.com/OpenRAC), whose Ratchet & Clank decompilations show how a project like this can be
  organised.
- [AutoMoo](https://github.com/AutoMoo) contributed newlib and GCC's libraries from their original sources, game
  functions, and the addresses of many library functions, from a separate rebuild that relinks the whole executable.
  [RareSlyFustic](https://github.com/RareSlyFustic) contributed a clean-up of navigation code.
- Tools and libraries of other projects: [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## License

Code written for this project is under the GNU General Public License v3.0 (see [LICENSE](LICENSE)). Files from other
projects keep their own licenses, and code reconstructed from the game's executables belongs to its copyright holders;
see [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

This project is not affiliated with or endorsed by Sony Interactive Entertainment. Ape Escape and PlayStation are its
trademarks, used here only to identify the game and the console.
