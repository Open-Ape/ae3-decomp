# The original source files

Most sources in this repository hold one function or a few, in folders named after addresses. The game was written in
larger files: one for the red boss, one for the net, one for the pause menu. [files.tsv](files.tsv) lists them, as far as
the executable still shows where each one began and ended: **486 files** with 23,250 functions in 27 areas. 167 of them
are together again in `src/game/`. The list is there so that people can work on what belongs together, and so that the
sources can become files again.

`python3 tools/original_files.py --write` makes the list from your own executable. Names, areas and subjects in it do
not come from the tool; they stay when the list is made again.

## The list

One line for each file, in the order of the executable, with tabs between the columns.

| Column | What it says |
|---|---|
| `first`, `last` | First and last normal function (NTSC-U addresses) |
| `area`, `name`, `subject` | Plain names given in this project; the original names are not known |
| `sure` | How sure the name is: `certain` (a class or a signature in the executable says it), `likely` (names of models, sounds, tables or menus in it), `guess`, `unknown` |
| `why` | What the file says about itself: `class` stands in front of classes from constructors and signatures; then names in the style of classes; then names that no other file has |
| `functions`, `bytes` | Its normal functions |
| `inline_first`, `inline`, `inline_bytes` | Its inline functions: the first one, how many, their size |
| `border`, `sign` | How sure the border in front of the file is, and what shows it (next section) |
| `place`, `inline_place` | Where the file begins among the normal and among the inline functions: `exact`, or how many places are possible and the first functions of the first and the last one |
| `versions` | Versions that show this border: `U` NTSC-U, `E` PAL, `J` NTSC-J |

## How the files were found

The linker put the object files one behind the other. Each section of the executable keeps their order:

- `0x00100380`-`0x003A6CEC`: the normal functions of the game, 11,884 of them.
- `0x003A6CF0`-`0x00441F3C`: libraries. The first part, up to `0x003C4A78`, is a packet library for the graphics chip
  that was built with other options than the game.
- `0x00441F40`-`0x00619D5C`: functions that several files can have, 11,366 of them. They were written inside classes,
  as `inline` or as templates. Each file brings its own copy, and the linker keeps the first one. They are not a second
  part of the game: each belongs to one of the files of the first part.
- The rest of `.text`: the same for the C++ library.
- Constants (`.rodata`), variables (`.data`, `.bss`) and the tables of virtual functions follow the same order.

So a file is one stretch in each section, and all sections agree on the order. Two kinds of facts follow.

**These functions come from one file.** A function and the constants it uses come from one file. If a function that
stands earlier uses a constant that stands later than one of the next function, both are from the same file, with
everything between them. Links to variables, to tables of virtual functions and from an inline function to its first
user work in the same way. A link counts only if it does not contradict a certain border; 213 of about 60,000 do.

**These come from two files.** The signs, the surest first, with the number of borders each one supports:

| Sign | Borders | Why it is a border |
|---|---:|---|
| `initialiser` | 140 | `.ctors` lists the functions that initialise the variables of a file. The compiler writes them behind all other functions |
| `header function` | 31 | A static function in a header is compiled into each file, at its start. The same code again means the next file |
| `header text` | 262 | A header holds the text `top level`, which nothing uses. It is the first constant of each file that includes the header |
| `text twice` | 238 | A text that is passed on by its address is stored once per file. The same text at two addresses belongs to two files. Texts that fill an array do not count: they are stored once per use |
| `inline constants` | 189 | The constants of a file's inline functions stand behind those of its normal functions. Where normal ones follow, a new file has begun. Texts that a table points to do not count: they stand where the table is defined |
| `header function at the end` | 13 | A static inline function of a header stands at the end of each file that uses it |
| `object class` | 66 | Objects of a stage name their class in the constructor. Two classes are nearly always in two files |
| `unused copy` | 23 | A text of an inline function that nothing uses: left over from a copy that the linker dropped. The weakest sign: it also turns up inside files |
| `subject` | 3 | Set by hand (`BY_HAND` in the tool): the functions on both sides were read, have different subjects and share nothing |

The list is the smallest number of borders that explains all signs. 377 of the 485 borders are `certain`: there is a
border, and no other one explains the sign. 108 are `likely`.

A certain border can still have an open place, when the functions around it use no constants. Among the normal functions
the place is exact for 309 borders, among the inline functions for 410. For some of them this is known because the file
begins like the one before it: the 55 classes for tables, for example, were made from one pattern of 13 functions. For
the others the list gives the possible places; the one chosen separates the fewest calls and shared variables. So 1,289
normal functions (11 %) and 928 inline ones (8 %) can belong to the file before or behind a border.

## How good the list is

`python3 tools/original_files.py --check` runs the search where the answer is known.

| Test | Borders known | Found at the place | Found near it, the range says so | Not found |
|---|---:|---:|---:|---:|
| Ends of the game's own files, hidden from the search | 140 | 80 | 31 | 29 |

| Library | Files | Borders known | Borders set | Right | Wrong |
|---|---:|---:|---:|---:|---:|
| zlib 1.2.1 | 8 | 7 | 1 | 1 | 0 |
| expat 1.95.8 | 3 | 2 | 1 | 1 | 0 |
| Lua 5.0 | 18 | 17 | 2 | 2 | 0 |
| Sg2 (six of its files name themselves in messages) | 6 | 5 | 0 | 0 | 0 |
| newlib | 76 | 75 | 2 | 2 | 0 |

- **Borders in the list are rarely wrong.** None of the six in the libraries is, though one of them only has a wide
  range. In the test with the hidden ends, two borders were set at 362 places that are certainly inside a file. All
  these places are at the end of a file, where the signs mislead most easily. When the ends are not hidden, the search
  leaves these places out. A `likely` border is what it says: the ones that rest on `unused copy` alone are the first
  to doubt.
- **Borders are missing.** The libraries are C and repeat few texts, so most of their files cannot be told apart. In the
  game four of five are found. If that holds for all files, the game had about 570, and some lines of the list are two
  files or more. Long ones are the first candidates; where a second topic shows, the subject says so.
- **Functions are rarely put together wrongly.** At none of the 140 hidden ends two files were joined.
- **A second look at the borders.** Variables and functions that only the functions around a border use are no sign for
  the search, so they can test the list. At the known ends of files 1 % of them have users on both sides, in the middle
  of a file 30 %. At the other borders it is 1 % for the certain and 4 % for the likely ones.
- **The other versions agree.** PAL and NTSC-J were linked separately, NTSC-J from code half a year older. PAL shows all
  482 borders that can be compared, NTSC-J 450 of 455. Neither joins two functions that the list puts into two files.
  The sources were nearly the same, though, so the same sign can mislead in all three.

## What the order says

The files stand in groups, and within a group they are in the order of the alphabet: the bosses (blue, goliac, pink,
red, specter, tomouki, white, yellow), or the objects of a stage from `AlertTrigger`, `AntLion` and `AttrVolSwitch` to
`Stone`, `SubCamera` and `Tie`. The groups are most likely the folders of the original, and the areas follow them where
possible. A file whose subject is not clear can often be placed between its neighbours.

Most names come from the texts of a file, not from reading its code. Where only a few functions of a large file have
texts, the name can fit those and miss the rest.

One original name is known: the messages of the text drawing say `fntpkt.cc`, with line numbers up to 2064. The sound
engine Sg2 names `sg2exst.c`, `sg2mod.c`, `sg2sep.c`, `sg2slotctrl.c`, `sg2vab.c` and `sg2malloc.c`.

All files of the game were compiled with one set of options, as far as the code shows it: of the 434 divisions in it
none has the check for a zero divisor, which the libraries have (`-mno-check-zero-division`).

## The areas

Written by `python3 tools/readability.py --write`. Functions and bytes include inline functions. *Together again* counts
the files of the original that stand in `src/game/` once more, with all their functions; the last two columns are
numbers of places in the sources: stand-ins of the decompiler (`arg0`, `M2C_FIELD`) and statements that only steer the
compiler.

<!-- readability -->
| Area | Files | Together again | Functions | With a real name | Bytes | Placeholders | Matching devices |
|---|---:|---:|---:|---:|---:|---:|---:|
| objects | 64 | 0 | 2,455 | 100.0 % | 533,308 | 12,515 | 2,264 |
| enemies | 38 | 10 | 4,224 | 100.0 % | 463,040 | 9,886 | 1,215 |
| bosses | 16 | 15 | 1,777 | 100.0 % | 419,232 | 0 | 590 |
| menus | 25 | 22 | 1,116 | 100.0 % | 383,520 | 295 | 438 |
| player | 25 | 17 | 1,750 | 100.0 % | 357,328 | 4,563 | 1,182 |
| cinema | 28 | 0 | 616 | 100.0 % | 300,368 | 2,500 | 518 |
| mgs | 35 | 0 | 824 | 100.0 % | 255,052 | 6,504 | 986 |
| monkeys | 21 | 10 | 1,300 | 100.0 % | 221,504 | 7,940 | 837 |
| models | 18 | 13 | 1,228 | 100.0 % | 197,216 | 752 | 428 |
| tables | 57 | 0 | 959 | 100.0 % | 162,344 | 16,044 | 13 |
| minigames | 10 | 0 | 254 | 100.0 % | 145,568 | 1,409 | 335 |
| text | 16 | 10 | 852 | 100.0 % | 135,240 | 718 | 198 |
| game | 18 | 11 | 540 | 100.0 % | 119,176 | 419 | 253 |
| gadgets | 9 | 9 | 448 | 100.0 % | 110,212 | 0 | 52 |
| scripts | 6 | 3 | 563 | 100.0 % | 105,344 | 133 | 185 |
| effects | 16 | 13 | 569 | 100.0 % | 99,212 | 55 | 186 |
| screen | 11 | 10 | 633 | 100.0 % | 93,700 | 82 | 148 |
| sound | 13 | 0 | 588 | 100.0 % | 90,612 | 2,311 | 104 |
| vehicles | 5 | 0 | 253 | 100.0 % | 89,672 | 1,153 | 380 |
| fortune | 5 | 0 | 132 | 100.0 % | 73,520 | 539 | 70 |
| debug | 7 | 0 | 386 | 100.0 % | 65,756 | 1,203 | 166 |
| files | 7 | 4 | 396 | 100.0 % | 61,108 | 31 | 33 |
| collision | 8 | 5 | 342 | 100.0 % | 61,012 | 0 | 143 |
| system | 14 | 11 | 437 | 100.0 % | 56,776 | 72 | 84 |
| camera | 5 | 4 | 225 | 100.0 % | 49,544 | 890 | 233 |
| demos | 5 | 0 | 235 | 100.0 % | 44,060 | 1,021 | 129 |
| movies | 4 | 0 | 148 | 100.0 % | 18,132 | 1,164 | 65 |
<!-- /readability -->

`enemies` has the most functions because one of its files, `enemies/create`, is the first that uses the templates of all
enemies: 1,395 inline functions. `mgs` is the mini game Mesal Gear Solid, `minigames` holds Ape Fist and Ape Throw,
`cinema` the mode for making films, `tables` the classes that read the tables of the game (`exdb`).

## Where to begin

For a reader, and for the [PC port](https://github.com/Open-Ape/ae3-port), the files that run first matter most. The
numbers come from recordings of the game: from the start to the title menu, and to the end of a session in the first
stages.

| Area | Functions | Run up to the title menu | Run by the end of the session |
|---|---:|---:|---:|
| text | 852 | 392 | 468 |
| models | 1,228 | 344 | 737 |
| tables | 959 | 339 | 463 |
| effects | 569 | 243 | 334 |
| sound | 588 | 227 | 331 |
| files | 396 | 192 | 247 |
| system | 437 | 189 | 247 |
| screen | 553 | 166 | 282 |
| menus | 1,116 | 93 | 458 |
| game | 625 | 90 | 332 |
| debug | 386 | 83 | 92 |
| collision | 342 | 51 | 174 |
| demos | 235 | 50 | 148 |
| bosses | 1,777 | 36 | 370 |
| monkeys | 1,300 | 30 | 515 |
| objects | 2,455 | 26 | 856 |
| scripts | 563 | 23 | 367 |
| enemies | 4,224 | 22 | 454 |
| movies | 148 | 22 | 85 |
| cinema | 616 | 20 | 40 |
| mgs | 824 | 9 | 21 |
| player | 1,750 | 9 | 793 |
| minigames | 254 | 4 | 4 |
| camera | 220 | 3 | 79 |
| gadgets | 448 | 3 | 165 |
| fortune | 132 | 2 | 23 |
| vehicles | 253 | 2 | 3 |

These numbers are older than the table above: since then `screen/layout_set` (85 functions) has moved from `game` to
`screen`, and `camera/sub_camera` (5) from `screen` to `camera`.

Up to the title menu 267 of the files run, by the end of the session 384. In this order they are worth reading first:

1. **Start, files, memory:** `system/start_and_heap`, `system/memory_manager`, `system/game_setup`,
   `files/file_system`, `files/file_read`, `system/gz_inflate`.
2. **Tables and texts:** `tables/table_base`, `tables/config_pool`, `text/text_files`, `text/font_loader`,
   `text/fntpkt`, `text/rich_text`.
3. **The picture:** `screen/screen`, `screen/texture_db`, `screen/menu_parts`, `screen/sprite_groups`,
   `models/i3d_manager`, `models/remora_object`, `models/scene`, `effects/emitter`.
4. **Sound:** `sound/sound_system`, `sound/sound_effects`, `sound/sound_stream`.
5. **The course of the game:** `game/scene_switch`, `menus/title_field`, `menus/title`, `menus/memory_card`.

Then the first stage: `game/field`, `game/area`, `objects/create`, `objects/entity`, `scripts/lua_functions`,
`player/player_body`, `player/ground`, `player/catching`, `monkeys/actions`, `enemies/gnd`.

## Working with the list

- Correct a name, an area or a subject in `files.tsv` and say why in the commit. Do not change the other columns by
  hand.
- Sources of one file can be put together. As a test, C sources whose declarations do not contradict each other were
  joined by the files of an earlier state of this list and compiled with one set of options (`-Os -G0
  -mno-check-zero-division -mvu0-use-vf1-vf31`): all 5,577 functions of 375 files still matched. That they match does
  not prove a border: they are compared one by one.
- When a border turns out to be wrong or missing, look for the sign that shows it and teach it to
  `tools/original_files.py`. If only the code shows it, add the first function behind it to `BY_HAND` there.
- `VERSION=SCPS_150.96 python3 tools/original_files.py --compare` marks the borders that another version shows.
