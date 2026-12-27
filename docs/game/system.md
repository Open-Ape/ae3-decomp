# The ground floor: start, memory, maps, handles, tools of the developers (area `system`)

What everything else stands on. Sources: [src/game/system](../../src/game/system), headers:
[include/game/system](../../include/game/system). How files are read is on a page of its own: [file_access.md](file_access.md).

## The course of the program

`main` ([main_loop.cpp](../../src/game/system/main_loop.cpp)) goes through four steps; what they call is in
[game_setup.cpp](../../src/game/system/game_setup.cpp), in the order in which it has to happen.

| Step | What happens |
|---|---|
| `game_setVersion`, `language_setDefault` | Television system, rate of the pictures (59.94 or 50), language, and where the program was started from ([region.h](../../include/game/system/region.h)). Read by nearly all others: `game_pictureTime` is what most timers add in each step |
| `game_start` | Second processor (IOP) and its ten modules, graphics chip, files, screen, models, texts |
| `game_loadData` | While the first loading picture is shown (in Europe after the choice of the language; in Japan it is a part of `game_start`): `/static` for the whole game, `/startup` while the tables are read |
| each frame: `game_update` | Controllers, the present scene, models, sound, files. Then `main` sends the picture |

`main_state` (0x635544) says where the program is. The value `MAIN_RESTART` would load all data again; nothing in the game sets it.

The stack lies at 0x1FA0000 (0x60000 bytes), behind the heap, and is filled with a text at the start; [stack_check.cpp](../../src/game/system/stack_check.cpp)
could measure how much of it was used, but is never called.

## Memory

The game has 32 MB and two ways to get memory from them.

| Who asks | Source | How it works |
|---|---|---|
| Models, textures, tables, files, whatever is large: `MemoryManager_allocate(bytes, tag, function)` | [memory_manager.cpp](../../src/game/system/memory_manager.cpp) | One heap from the end of the program to `0x1FA0000`. Unit 128 bytes, with a header of 128 bytes in front of each block, so everything can be sent by DMA as it is. First free block that fits |
| C++ objects (`new`), Lua, the sound engine, the C and C++ libraries: `malloc` | [dlmalloc_heap.c](../../src/game/system/dlmalloc_heap.c) | Doug Lea's allocator 2.7 in one block of `0x270000` bytes, which it gets from the MemoryManager. The last 0x4000 bytes are a reserve: the first request that finds the memory full fails, the next one gets the reserve |
| Many objects of one size: `MemoryPool_allocate` | [memory_pool.cpp](../../src/game/system/memory_pool.cpp) | Blocks of 8, 24 ... elements from one of the two above; single elements go back to the pool, blocks only at its end |

- The display for the developers shows both with their free bytes: `REGN` is the MemoryManager, `HEAP` is malloc.
- Every block of the MemoryManager carries a **tag** ("gzinf", "pool", "command_buffer") and the signature of the function that
  allocated it. In a memory dump they tell what a block is: the tag is 0x40 behind the start of the header, the header 0x80 in
  front of the block. Many original names of this project come from these signatures.
- **Groups.** A mode of the game ("Title", "ApeFist", "Gallery", "secret") calls `MemoryManager_pushGroup` when it begins and
  `MemoryManager_popGroup` when it ends; blocks belong to the group in which they were allocated. This found forgotten blocks during
  the development. In the finished game the groups are still kept, but nothing is reported or freed.
- For modders: `MemoryManager_allocate` does not test whether the heap is full. The tag is then written in front of address 0, and the game stops with an
  exception. Larger models need memory that something else gives up.

## Finding things: maps with names

Nearly everything has a name of up to 31 characters, packed into two 128-bit integers (`simd::Octaword`), and is found through a
`NameMap` ([name_map.h](../../include/game/system/name_map.h)): the rows of all tables, models, textures, sounds. It is a hash table with 128 lists;
the hash is the sum of the characters, so "ab" and "ba" share a list. A map does not own its values: who puts objects in has to delete
them, usually with a visitor (`NameMap_forEach`). A name can be entered twice; the first entry wins until it is removed.

## Objects that can go away: handles

A sound that is playing or a text on the screen may end at any time. Others hold an `SHandle` for it
([handle.h](../../include/game/system/handle.h)): a number, counted up from 1 since the start and never used twice. `SHandle_h2p` (its original name
stands for "handle to pointer") gives the object, or 0 after its owner has called `SHandle::kill`. So the numbers of two handles also say which object is older.

## Variables of the scripts and the saved game

`Variables` ([variables.h](../../include/game/system/variables.h)) holds numbers and texts with names. The scripts of the stages read and write them
(`script_stage_var_get_int`, `script_gw_get_string`), the state of the game is kept in them, and they go into the saved game **as text**, one line for each:
name, space, value in hexadecimal digits. In a saved game this text stands behind the state of the player,
and both are packed by `GZDeflator`. Reading stops with an error at the first line that has neither 2 nor 9 words.

## Packed files

`gzinf_...` ([gz_inflate.h](../../include/game/system/gz_inflate.h)) unpacks with zlib 1.2.1. The format is the unpacked size in 4 bytes, then a deflate stream without the
header of zlib: `zlib.decompress(data[4:], -15)` reads it in Python. A file is unpacked **over itself**: the packed data moves to the end of the room, the unpacked
data grows towards it from the start. When less than 256 KB of packed data are left, they are copied to a place of their own, so that nothing is
overwritten before it was read.

## Smaller parts

| What | Source |
|---|---|
| `Random_int`, `Random_float`, ...: Mersenne Twister. `gameRandom` serves most of the game (particles have generators of their own outside of Japan). It starts with the seed 5489 each time the program starts, and again in front of a recorded demonstration | [random.cpp](../../src/game/system/random.cpp) |
| `fastSin`, `fastCos`, `fastTan`, `fastAtan`: short polynomials | [fast_math.cpp](../../src/game/system/fast_math.cpp) |
| `Curve`: paths of missiles, cameras and moving characters through three or four points, Bezier or flatter; moves on by a distance, not by a time | [curve.cpp](../../src/game/system/curve.cpp) |
| `LuaScript`: one Lua 5.0 state without any libraries | [lua_script.cpp](../../src/game/system/lua_script.cpp) |
| `LetterFlags`: columns of tables whose flags are Japanese letters, one for each bit | [helpers.cpp](../../src/game/system/helpers.cpp) |
| `AreaInfo_getTutorialGadget`, `AreaInfo_getTutorialCostume`: in the stage "tg_ami" gadget 2, the net, is tried out | [tutorial_stages.cpp](../../src/game/system/tutorial_stages.cpp) |
| `reboot_...`: loads `host0:./saru3.elf` from the computer of the developers and starts it | [reboot.cpp](../../src/game/system/reboot.cpp) |

## What the developers left in the game

The switches work as soon as someone sets them; the button SELECT and the file need `game_buildKind` (0x635470) 0 in place of 2. Texts are not
drawn any more, because the functions that write letters are empty.

- **Preferences** ([preference.h](../../include/game/system/preference.h)): 32 switches with their original names (`show_navigation`, `monkey_debug`, `photo_mode`, `disable_bgm`, ...),
  one byte each from 0x6354E2 on, and what each of them does. Each developer had a file `preference/<name>.xml`. SELECT shows the consoles and some more displays, or hides all.
- **Consoles** ([console.h](../../include/game/system/console.h)): three places for texts on the screen, with a printf.
- **Menus** ([debug_menu_window.h](../../include/game/system/debug_menu_window.h)): windows with lists of entries, opened by nearly twenty places of the game.
- **Controllers** ([pad_input.h](../../include/game/system/pad_input.h)): the layout of the buttons and sticks at 0x6496F8, for everything that reads them.

## Smaller parts for pictures

- [ipu_queue.cpp](../../src/game/system/ipu_queue.cpp): up to 64 pictures, of films or single ones, wait for the picture decoder (IPU). `main` starts the queue once in each frame, interrupts do the rest.
- [packed_pixels.cpp](../../src/game/system/packed_pixels.cpp), [loading_picture.cpp](../../src/game/system/loading_picture.cpp),
  [terrain_wires.cpp](../../src/game/system/terrain_wires.cpp): rows of pixels for films and palettes, the packed picture "now loading", the ground as lines for the developers.
- [search_path.cpp](../../src/game/system/search_path/search_path.cpp): the folders in which the textures of effects are looked for.

## What surprised us

- `crc32` has the name of zlib's function, but only two parameters. It protects the saved games.
- `NameMap_remove` and `HandleMap_remove` read address 0 if the list of the key is empty. The callers probably remove only what is there.
- `LuaScript::getName` leaves the stack wrong after a variable that does not exist: every later call then gives an empty name.
- `LuaScript::callWithTable` hands as many arguments to the script as there are pairs in the table, so it is right for exactly one pair.
