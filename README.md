<p align="center"><img src="docs/images/open-ape-logo.png" alt="Open-Ape" width="160"></p>

# ae3-decomp

[![NTSC-U](https://img.shields.io/endpoint?url=https://raw.githubusercontent.com/Open-Ape/ae3-decomp/main/docs/progress.json)](docs/build/versions.md)
[![PAL](https://img.shields.io/endpoint?url=https://raw.githubusercontent.com/Open-Ape/ae3-decomp/main/docs/progress_SCES_536.42.json)](docs/build/versions.md)
[![NTSC-J](https://img.shields.io/endpoint?url=https://raw.githubusercontent.com/Open-Ape/ae3-decomp/main/docs/progress_SCPS_150.96.json)](docs/build/versions.md)
[![NTSC-U code](https://bytematch.dev/Open-Ape/ae3-decomp.svg?mode=shield&label=NTSC-U%20code&measure=matched_code_percent&version=SCUS_975.01)](https://bytematch.dev/Open-Ape/ae3-decomp/SCUS_975.01)
[![PAL code](https://bytematch.dev/Open-Ape/ae3-decomp.svg?mode=shield&label=PAL%20code&measure=matched_code_percent&version=SCES_536.42)](https://bytematch.dev/Open-Ape/ae3-decomp/SCES_536.42)
[![NTSC-J code](https://bytematch.dev/Open-Ape/ae3-decomp.svg?mode=shield&label=NTSC-J%20code&measure=matched_code_percent&version=SCPS_150.96)](https://bytematch.dev/Open-Ape/ae3-decomp/SCPS_150.96)
[![Repository check](https://github.com/Open-Ape/ae3-decomp/actions/workflows/check.yml/badge.svg)](https://github.com/Open-Ape/ae3-decomp/actions/workflows/check.yml)
[![Discord](https://img.shields.io/badge/Discord-join%20us-5865F2?logo=discord&logoColor=white)](https://discord.gg/NeUzz78wzC)

A matching decompilation of **Ape Escape 3** for PlayStation 2: C and C++ source code that compiles to the same machine
code as the game's executable. One source tree serves the American, the European and the Japanese version (*Saru! Get
You! 3*). Part of [Open-Ape](https://github.com/Open-Ape).

The decompilation is the base for a native PC port, [ae3-port](https://github.com/Open-Ape/ae3-port), in the style of
OpenGOAL and OpenRAC: the game's own code compiled for PC with its own renderer, no emulation. It is in early development.

> **Warning.** This repository contains no game data, executables, disc images or proprietary toolchains. You need your
> own copy of the game. Read [LEGAL.md](LEGAL.md) before contributing.

## Status

Every function of the game is matched, in all three versions.

| Version | Executable | Functions matched | Code bytes matched |
|---|---|---|---|
| NTSC-U | `SCUS_975.01` | 27,163 of 27,163 (100.00 %) | 100.00 % |
| PAL | `SCES_536.42` | 27,163 of 27,163 (100.00 %) | 100.00 % |
| NTSC-J | `SCPS_150.96` | 26,985 of 26,985 (100.00 %) | 100.00 % |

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
- **Names.** Most functions of the game are named after their NTSC-U address (`func_0021AFB8`), and many types are
  placeholders.
- **Help for the compiler.** Many functions match only with a *matching device* in the source (a register pin, an empty
  asm statement, a volatile access; marked in about 4,500 of 21,100 source files) or with an extra compiler option for
  their folder (about 1,350 functions). Some vector routines are one asm block that follows the retail instructions. See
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

Start with [CONTRIBUTING.md](CONTRIBUTING.md). The work that is left is on names, types, headers and data
([docs/ROADMAP.md](docs/ROADMAP.md)). All docs are listed in [docs/README.md](docs/README.md). Questions and discussion:
[Discord](https://discord.gg/NeUzz78wzC). Keep the build matching retail. Never commit game images, extracted game data,
disassembly or proprietary compiler binaries.

## Related projects and credits

- [reape3](https://github.com/Open-Ape/reape3), also part of Open-Ape: an experimental static recompilation that runs
  the game's original program on a model of the console. It is used as a research tool; the planned port does not build
  on it.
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
