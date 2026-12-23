# Game versions

The repository holds one source tree for three releases of the game. Each release has its own executable check, split,
comparison results and progress numbers.

| Region | `VERSION` | Built | Notes |
|---|---|---|---|
| NTSC-U | `SCUS_975.01` (default) | 2005-12-16 | names in the repository carry its addresses |
| PAL (En, Fr, De, Es, It) | `SCES_536.42` | 2006-02-21 | the same code at other addresses, except for 17 functions |
| NTSC-J | `SCPS_150.96` | 2005-06-21 | "Saru! Get You! 3", half a year older than NTSC-U |

| `.text` of the executable | NTSC-U | PAL | NTSC-J |
|---|---:|---:|---:|
| Functions | 27,163 | 27,163 | 26,985 |
| of these with a matching source | 27,163 | 27,163 | 26,985 |
| Code bytes | 5,399,344 | 5,400,196 | 5,334,836 |
| of these with a matching source | 5,399,344 | 5,400,196 | 5,334,836 |

28 of the functions (5,524 bytes) were assembly in the original program and have assembly sources (`src/asm/`), the same
for all versions. After a build, `VERSION=<version> python3 tools/progress.py --complete` prints these
numbers.

## Names and addresses

A name such as `func_00159B68` or `D_00635470` is the NTSC-U address of the function or object, in every version. For
another version the tools (`tools/symbols.py`) move the name to its address there:

- `config/<version>.map.txt` holds the offsets. `python3 tools/version_map.py <version>` writes it from the two
  executables: functions are found by their code with the address fields masked and by the calls that lead to them,
  data by the address fields of equal functions. `none` marks functions that have no equal counterpart.
- `config/<version>.symbol_addrs.txt` places single names: functions that differ, and data that the map puts in the
  wrong place. It wins over the map. All names of the same NTSC-U address move together (`malloc` and
  `func_00101584`).
- A name with a tag belongs to one version only: `func_JP_001E80D0`, `D_JP_006BD440`, `D_PAL_006F7860`. Its number is
  the address in that version. The split of the Japanese version gives such a name to everything that has no NTSC-U
  name, so an address of one version is never taken for an address of another.

So `func_00159B68` is compared at 0x00159B68 in NTSC-U, at 0x00159C88 in PAL and at 0x001589A0 in NTSC-J, from the same
source file.

## Building another version

Build NTSC-U first ([building.md](building.md)): the names of the other splits are taken from its split (`asm/`), and
its objects are used again. Then, for PAL (for the Japanese version write `SCPS_150.96` everywhere):

```
cp /path/to/SCES_536.42 baserom/
VERSION=SCES_536.42 python3 tools/check_baserom.py
VERSION=SCES_536.42 python3 tools/version_symbols.py       # names for the split: build/SCES_536.42/symbol_addrs.txt
.venv/bin/python -m splat split config/SCES_536.42.yaml    # writes build/SCES_536.42/asm (not committed)
VERSION=SCES_536.42 bash tools/build.sh                    # compares every function with the PAL executable
VERSION=SCES_536.42 bash tools/check_one.sh src/m2c/0015/func_00159B68.c --diff
VERSION=SCES_536.42 python3 tools/progress.py --complete   # lists what is missing, if anything
```

The results are kept in `build/<version>/`. A source without a version switch compiles to the same object for every
version, so `tools/build.sh` takes its NTSC-U object from `build/obj` and compiles only the others; with those objects
in place a second version takes one to three minutes. `tools/prepush.sh` checks NTSC-U and then every other version
whose executable and split are present.

## Code that differs

A function that is not the same in every version keeps one source file. The build defines `VERSION_SCES_53642` for PAL
and `VERSION_SCPS_15096` for the Japanese version, and nothing for NTSC-U:

```c
void func_00159BEC(void) {
#if defined(VERSION_SCES_53642)
    func_00159C04(4);
#elif defined(VERSION_SCPS_15096)
    D_006354CC = 0;
#else
    func_00159C04(2);
#endif
}
```

The file has to match in all versions. A function that only the Japanese version has gets a tagged name and a file in
`src/jp/`, whose whole content stands inside `#ifdef VERSION_SCPS_15096`. The rules for such branches, and the steps for
adding one, are in [workflow.md](../contributing/workflow.md#code-that-differs-between-versions).

## What differs in the PAL version

Little, because the NTSC-U code is already prepared for Europe: it has the European languages, their save file names
and tests for a 50 Hz display mode (`D_00635480`). The 17 functions that differ are these:

- **Start:** `func_00159B68` sets 50 frames per second instead of 59.94 and turns the 50 Hz mode on; `func_00159BEC`
  starts with the language `uk` instead of `us`.
- **Countdown of the time attack:** in the European languages the animation advances by 0.6 instead of 0.5 per frame,
  and a counter of its own times the sounds (`func_002B3434`, `func_002B3630`, `func_002B391C`, `func_002B392C`, and
  `func_00291918`, `func_004F26AC` and `func_00525920`, which allocate the larger object).
- **Movies:** the movie table has one more entry, and one clip always shows its subtitles in the European languages
  (`func_00279D14`, `func_00289244`, `func_004E2148`, `func_004E2730`).
- **Texts:** a German and a second English title for cinema saves (`func_0012250C`), the spacing of one more character
  (`func_001EDA1C`), another default player name in the cinema mode (`func_0012C010`) and another position of a caption
  (`func_00116320`).

## What differs in the Japanese version

The Japanese executable shows the same program half a year earlier. About 26,000 of its functions (96 %) are the same as
in NTSC-U apart from addresses. 210 NTSC-U functions are missing, and 32 functions exist only there. The rest is older
code, for example:

- **Languages.** The table of languages (`D_00635490`) has three entries: `jp`, `jp2` and `us`. NTSC-U and PAL have
  fifteen: `jp`, `jp2`, `us`, `us2`, `uk`, `de`, `es`, `fr`, `it`, `uk2`, `de2`, `es2`, `fr2`, `it2` and `kr`. The
  Japanese executable knows only its own save files (`BISCPS-15096`), the later ones know those of all three regions.
- **Texts in the code.** Some texts that the later versions look up by a key (`cinema_add_001`) are Japanese strings in
  the source. Dates follow the console's date setting (`sceScfGetDateNotation`), later the language.
- **Text system.** There is one font at a time instead of a table of fonts (`func_001EB964`), packed colors take 64
  bits instead of 32, and the spacing of the debug fonts stands in the code instead of in a file (`func_JP_001E80D0`).
  Debug text is turned from UTF-8 into EUC-JP, with conversion tables for the JIS character sets (`func_JP_001EDC84`,
  `func_JP_001EF858`).
- **Display.** Many sizes, positions and frame counts are constants for 448 lines and 60 Hz, where the later code
  computes them from the display mode and the screen height (`func_005331A0`, `MGSRadarEntity_construct`, `func_0035F97C`).
- **Random numbers.** The later versions draw most of them with a function call (`func_0036F548`). The Japanese code
  draws them in place from the generator of the VU0: it has 141 `vrnext.x` instructions, NTSC-U has 12.
- **Smaller objects.** The player takes 0x800 bytes instead of 0x810, a text dialog 0x620 instead of 0x760. The clock of
  the cinema mode keeps the frame as a whole number only. The movie table has 23 entries instead of 32; no movie has a
  second size there.
- **Rules of the game.** A run along a wall ends after a number of frames, later after a distance (`func_005942BC`). The
  strong hit effect starts above 10 points of damage, later above 11 (`func_00174FE4`). The hit kind
  `damage2player.fire` does not exist yet (`CarEntity_onTouch`).
- **Only here.** One of four password sets is chosen by a flag, by the start-up argument or by the week of the console's
  clock (`src/jp/0020/`). Pad recordings are written to a file and read back in blocks (`src/jp/0026/`, `src/jp/0050/`).

The sources with a Japanese branch name the difference in a comment where it is known.
