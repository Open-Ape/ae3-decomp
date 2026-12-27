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

A matching decompilation of **Ape Escape 3** for PlayStation 2: C and C++ source code that compiles to the same machine
code as the game's executable. One source tree serves the American, the European and the Japanese version (*Saru! Get
You! 3*). Part of [Open-Ape](https://github.com/Open-Ape).

The decompilation is the base for a native PC port, [ae3-port](https://github.com/Open-Ape/ae3-port), in the style of
OpenGOAL and OpenRAC: the game's own code compiled for PC with its own renderer, no emulation. An early version of it can
be played from the beginning to the end.

> **Warning.** This repository contains no game data, executables, disc images or proprietary toolchains. You need your
> own copy of the game. Read [LEGAL.md](LEGAL.md) before contributing.

## Status

Every function of the game is matched, in all three versions.

| Version | Executable | Functions matched | Code bytes matched |
|---|---|---|---|
| NTSC-U | `SCUS_975.01` | 27,163 of 27,163 (100.00 %) | 100.00 % |
| PAL | `SCES_536.42` | 27,163 of 27,163 (100.00 %) | 100.00 % |
| NTSC-J | `SCPS_150.96` | 26,985 of 26,985 (100.00 %) | 100.00 % |

### Names

Every function has a name now. Each stands in [config/symbol_addrs.txt](config/symbol_addrs.txt), with the reason for it
where the name is ours.

<picture>
<source media="(prefers-color-scheme: dark)" srcset="docs/progress/names-dark.svg">
<img src="docs/progress/names-light.svg" width="680" alt="How many functions have a real name: all, the game's own code, the libraries, and each area of the game">
</picture>

The names come from the game itself where it shows them: 310 classes are called what the original program calls them
([docs/game/classes.md](docs/game/classes.md) gives the reason for each). Libraries with a public source have the names of
that source. The others are ours and say what a function does. No compiler can check them as it checks the bytes, so some
will be wrong. If you find a better one, [docs/contributing/style.md](docs/contributing/style.md#names) explains how to
change it. Variables, fields and arguments still have many placeholders.

The game was written in several hundred source files, one for the net, one for the pink boss, one for the pause menu. 486
of them can still be told apart in the executable ([docs/game/files.md](docs/game/files.md)). The areas above come from
this list, and the goal is that the sources become these files again, so that somebody who knows C++ can open one and
read it. How far that is:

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

The sources are C and C++, except for 28 functions (5,524 bytes) that were assembly in the original program and are
assembly here too (`src/asm/`): MPEG motion compensation, program entry, exception and thread switching, `setjmp` and
`longjmp`, a cache routine and a kernel call. Another 164, nearly all of them kernel call stubs, were assembly as well;
they are written as C functions around the instruction. `config/original_asm.txt` lists both groups, and the build
refuses an assembly source for any other function.

**Matched** means that the compiled function is the same as in the executable, byte for byte and at its exact length.
Addresses are filled in by the linker's rules and compared too, and so are the function's strings, constants and jump
tables ([docs/contributing/workflow.md](docs/contributing/workflow.md)).

What the numbers do not say:

- **Data.** The game's tables, models, text and VU microcode are not in this repository. The sources refer to them by
  address.
- **Linking.** No complete executable is linked yet. The functions are compared one by one.
- **Types.** Many structs and variables still have the placeholders of the decompiler. Making the sources readable is the
  goal of the present work ([docs/ROADMAP.md](docs/ROADMAP.md)).
- **Help for the compiler.** Many functions match only with a *matching device* in the source (a register pin, an empty
  asm statement, a volatile access; marked in about 2,800 of 11,600 source files) or with an extra compiler option for
  their folder (about 1,000 functions). Some vector routines are one asm block that follows the retail instructions. See
  [docs/contributing/vu0_and_128bit.md](docs/contributing/vu0_and_128bit.md) and [src/README.md](src/README.md).

Most of the game's own code was built with Sony's EE GCC 3.2 at `-Os`, the libraries with four other EE GCC releases
([docs/build/toolchain.md](docs/build/toolchain.md)). Libraries with public source are built from that source in
`src/lib/`: Lua 5.0 (399 functions), expat 1.95.8 (261), newlib (161), zlib 1.2.1 (64) and GCC's libgcc, libsupc++ and
libstdc++.

`python3 tools/progress.py` prints the current numbers. [ByteMatch](https://bytematch.dev/Open-Ape/ae3-decomp) tracks all
three versions with a comparison of its own ([objdiff](https://github.com/encounter/objdiff)).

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

How one source tree covers all three, and what differs: [docs/build/versions.md](docs/build/versions.md).

## Setup

On Linux, or on Windows in WSL:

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

`tools/build.sh` needs five releases of Sony's EE GCC, which are not part of this repository. One of them is enough to
check the game's own code with `tools/check_one.sh`. Where to get them, the packages they need and every step in detail:
[docs/build/building.md](docs/build/building.md).

## Contributing

Start with [CONTRIBUTING.md](CONTRIBUTING.md). The work that is left is on types, headers and data
([docs/ROADMAP.md](docs/ROADMAP.md)). All docs are listed in [docs/README.md](docs/README.md). Questions and discussion:
[Discord](https://discord.gg/NeUzz78wzC). Keep the build matching retail. Never commit game images, extracted game data,
disassembly or proprietary compiler binaries.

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
