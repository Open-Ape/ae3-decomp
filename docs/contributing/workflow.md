# Matching workflow

Every function that was compiled from C or C++ has a source that gives the retail bytes, in all three versions of the
game. What is left is to make these sources better while they keep matching
([What is left to do](#what-is-left-to-do)). This page says how a change is checked, what counts as a match, how code
that differs between the versions is written, and what we know about the code the compiler makes.

## Changing a function

1. Set up the build once: [building.md](../build/building.md).
2. Find the source: `git grep -n I3dCollisionData_findKey src`. The retail code is in `asm/1000.s` after the split.
3. Change the source and check it: `bash tools/check_one.sh src/m2c/003A/I3dCollisionData_findKey.c --diff`. This takes
   seconds. `OK (matches)` with `0 unresolved` is a match. For everything else `--diff` shows the retail code beside the
   new code.
4. Check it for the other versions you have set up, for example
   `VERSION=SCES_536.42 bash tools/check_one.sh src/m2c/003A/I3dCollisionData_findKey.c --diff`. A source with a version
   switch has to match in all of them.
5. Before a pull request: `bash tools/prepush.sh`. It checks the repository and builds every version that is set up.

Changing a header or a shared struct can change the code of every file that uses it: run the full build after that.

## What counts as a match

`tools/compare_obj.py` compares one object with the executable, `tools/compare_all.py` all objects of a build. A
function is matched when all of this is true:

- **Whole function, exact length.** Every byte from its first to its last instruction is the same. A shorter or longer
  version is reported as `DIFFERS (size)`. The length comes from the split.
- **Right section.** Code has to be in `.text`, and the data it uses in the section where retail has it.
- **Every relocated field.** Call targets, the `%hi`/`%lo` halves of addresses and `$gp` offsets are filled in by the
  linker's own rules and then compared. A `%hi` belongs to the next `%lo` in the relocation table. This works because
  symbols have a line in `config/` or are named after their retail address (`D_XXXXXXXX`).
- **The function's own data.** Strings, tables and constants that the source defines itself have no name with an
  address. Their address is the one that the retail instructions load, and what lies there has to be the same: the
  whole string, every entry of a jump table, the whole constant. One item can have only one address, and two items
  cannot share bytes. Otherwise no linker could make the retail file from the object.
- **The order of the constants.** The numbers a function loads from memory have to stand in the same order and at the
  same distances as in retail. The compiler lists them in the order in which the source needs them, so another order
  means that the original source was written in another way, even if all instructions are the same.
- **Nothing unresolved.** A field that cannot be placed is counted as `unresolved`
  (`tools/compare_obj.py --unresolved` lists them). A function with an unresolved field is not counted.

Named data that a source defines (zlib's `z_errmsg`, a table called `D_XXXXXXXX`) is compared completely as well.

`tools/progress.py --complete` reads the whole `.text` section: it lists every function that is neither matched nor
known assembly, and everything outside the functions that is not padding, and ends with an error if there is any.

What is not compared: the rest of the game's data (tables, models, text, VU microcode), which the sources refer to by
address; and functions that the sources produce but the game does not have, such as unused library functions and extra
copies of constructors. The build prints how many of these there are.

## Code that differs between versions

`VERSION_SCES_53642` is defined for PAL and `VERSION_SCPS_15096` for the Japanese version. Without either, a source is
compiled for NTSC-U. How names and addresses work is described in [versions.md](../build/versions.md).

To add a function that differs in one version:

1. Make sure that it is the same function. Small functions are often equal to others, so a name can sit at the wrong
   place. Compare the callers in both splits (`asm/`, `build/<version>/asm/`).
2. Give it its address in that version, in `config/<version>.symbol_addrs.txt`:
   `language_setDefault = 0x00159D10; // type:func`. Correct a wrong line there instead of writing the branch for another
   function. If the split has the wrong borders, run `tools/version_symbols.py` and the split of that version again.
3. If NTSC-U has no such function, it gets a name in `config/<version>.symbol_addrs.txt`, with its address there and the
   reason for the name, and a source of its own in `src/jp/`.
4. Write the branch, and check the file for every version.

Rules for the branches:

- **Only real differences.** Use the switch only where the retail code differs. Lines outside the branches have to
  give the same code in all versions; if such a line had to change for one version, say why in a comment.
- **Class layouts.** If a class lacks a member in one version, take the member out at its own place with one `#ifndef`
  and a comment, in every file that defines the class, with the same name and the same condition. An offset that is
  only known from one version is not written down for another.
- **Names keep their meaning.** Never define one function as another (`#define effects_randomVector randomVectorZeroToOne`). If a
  callee, a variable or a number differs, declare both under the switch and give them one neutral name there, such as
  `randomUnit()` or `STRONG_HIT`. The shared code uses only that name.
- **One difference, one switch.** If the same difference comes back in a file, put it into one `static inline` helper.
  Look for an existing helper first, and use the same name and the same text in every file.
- **Complete statements.** Braces balance inside every branch. If only the signature differs, only the signature lines
  stand in the branch and the opening brace comes after `#endif`.
- **Two clean versions.** If a function of up to about 15 lines needs more than one switch in its body, write it twice
  in full, with one comment line above that says what differs.
- **Devices are marked in each branch.** A matching device that only one version needs has its own comment there.

## Matching devices

When no plain C or C++ form gives the retail instruction order or registers, a source may use a matching device: a
construct that steers the compiler and does nothing else. Typical ones are

- an empty `asm` statement, which keeps instructions apart, or keeps a value in a register up to that point;
- a register pin (`register s32 x asm("a2")`);
- a `volatile` access that keeps a load or store in its place;
- a declaration that differs from the definition (another return type, `weak` linkage), or a variable that only takes
  part in the choice of registers;
- `always_inline`, and a folder whose `build.flags` add a compiler option ([src/README.md](../../src/README.md)).

Each one gets a comment that begins with `matching device:` and says what it does. About 2,800 of the 11,600
sources have such a comment. About 130 others still contain a pin or an empty `asm` without one, and others an
`always_inline`: add the comment when you change such a file. A device must not change what the function does. The
game's bytes written as data are never a match.

A function without devices is better than one with them. Many were added while searching, and some turn out not to be
needed once types or statement order are right.

Inline assembly for VU0 and 128-bit instructions has its own page: [vu0_and_128bit.md](vu0_and_128bit.md).

## Functions that were assembly in the original program

`config/original_asm.txt` lists 192 functions that were written in assembly: the EE kernel call stubs, libmpeg's
motion compensation, program entry, exception and thread switch code, `setjmp` and `longjmp`, and a few cache and
timer routines of the SDK.

- 164 of them have a source here, a C function around the instruction, and count as matched: 162 kernel call stubs,
  `SetT2` and `_sceSDC` (`src/lib/sdk/`).
- 28 (5,524 bytes) have an assembly source in `src/asm/`, written by hand with names and comments. `include/asm.h` has
  the register names and the `LEAF` and `END` macros. `tools/build.sh` compares them like every other function.

Only functions on this list may have an assembly source: `tools/compare_all.py` fails otherwise. Compiled code needs a
source in C or C++, and the game's bytes written as data are never a source, in assembly either.

Add a function to the list only when its retail code shows that it was written by hand, by instructions or a use of
registers that the compiler never produces, and say in the pull request what that is. 128-bit instructions alone show
nothing: the string and memory routines of the C library stood on this list until December 2026 because of them, but
they are compiled code and match from C.

## What is left to do

- **Names.** All functions have one, but most variables are only known by their address. A name needs a reason that others
  can check, and the name of a function can be wrong, too ([style.md](style.md)).
- **Types.** About 4,500 of the 11,600 sources still use the placeholder types of the decompiler (`M2C_FIELD`,
  `M2C_UNK`), and prototypes differ between files. Shared headers with the real structs replace both:
  `tools/shared_struct.py` joins the local structs of a class into one ([shared_structs.md](shared_structs.md)).
- **Devices.** Replace a matching device by the plain form that gives the same code, and take a function out of a
  folder with an extra option if it matches without.
- **Data.** The tables, strings and other data of the game are not in the sources. Defining them, in the order of the
  original files, is the way to a complete executable that can be linked.
- **Description.** What a system does and how its parts work together belongs in [docs/game/](../game/README.md).

## What changes the generated code

These patterns come from functions that were a few instructions off.

- **Calls through function pointers.** GCC loads the target into `v0` for a pointer that returns a value and into `t7`
  for one that returns `void`: retail `lw t7,N(t7); jalr t7` means that the slot returns `void`. Many small game
  functions are null-checked virtual calls of this shape (`if (p->m) p->m->vt[3](p->m)`).
- **Parameters that are passed on.** A wrapper that forwards its own arguments leaves those registers untouched, so a
  decompiler drops them: retail `li a1,8` against `li a0,8` means `f(a0) { g(a0, 8); }`. The EE passes arguments 5 to
  8 in `t0`-`t3`.
- **Empty varargs functions.** A function that only stores `a1`-`a3` and `t0`-`t3` into a frame is
  `void f(s32 a0, ...) {}`; a larger frame has an unused local array (a debug print that was compiled out).
- **Operand order.** When retail adds base and index the other way round, an explicit `(u8 *)p + (i << n)` or a
  separate pointer to the element can turn it.
- **Structs passed by value.** A struct larger than 8 bytes is copied to the caller's stack and passed by address:
  retail `lq`/`sq` pairs into the frame, then `move a1,sp`. Passing `*(Blk2 *)b` directly lets GCC pass `b` without a
  copy, so make the copy a local (`TextFaceListener_on3dc`, `TrapBlut_sendCommand`, `status_prepareForLastStage`). When several branches pass the
  same stack address to a reference parameter, declare one local outside the branches
  ([selection_updates.c](../../src/m2c/0015/selection_updates.c)).
- **Other kinds of argument.** `por aN,zero,aM` is a 128-bit move, so the parameter is an `s128`. A constant that
  retail puts into `$f12` means that the callee takes an `f32` there.
- **Store order and types.** The compiler may move a load past a store of another type. Reading a field as `void *`
  instead of `s32`, or two fields as members of one struct instead of through casts, changes what it may move.
- **Control flow.** A ternary minimum or maximum can compile to another comparison than retail's `movn`
  (`v = K; if (x < K) v = x;` instead). `for` loops with array indexing, a `ret` variable instead of a direct
  `return f();`, and the order of `switch` cases change the code too.
- **Arguments around a call.** Retail `move a0,sN; jal f; move a1,v0` where the C gives the reverse: declare `f` as
  returning a value, even when the result is ignored.
- **Virtual calls through an inline wrapper.** `static inline s32 call(Obj *o) { return o->vtbl->fn(o); }` puts the
  vtable into `t6`; the same call written directly gives `t7`.
- **Function-local statics.** Guard byte, initialisation, guard = 1: a `*(volatile s8 *)&guard = 1` store keeps
  retail's order.
- **Tail calls that retail does not take.** A wrapper with `jal` and an epilogue where the C gives `j`. Three causes
  are known:
  - Several calls share one exit: one variable for the result and one `return` at the end
    (`T *r; if (c) r = f(); else r = g(); return r;`), not a `return` in each branch.
  - The callee returns a narrower type (`bool`, `u8`). Use this only where the value really is one. A pointer or a
    number declared as `u8` gives the same bytes here and loses its upper bits on every other machine.
  - The call stands in a destructor (g++ never makes a tail call there).
- **Constants.** A constant enters the function's list when the source first needs it. A block that ends up last in
  the executable can have come first in the source, and a statement that was written twice and merged later counts at
  its first copy.
- **C++.** Pointer-to-member calls (the virtual flag in the low bit of the delta) and libstdc++ templates such as
  `std::vector::_M_insert_aux` match as C++ with minimal copies of the STL pieces; placement `operator new` has to be
  declared `throw()`. A destructor stores the vtable pointer and calls the destructor of the base class. g++ writes a
  base-object (D2) and a complete-object (D1) copy with the same code. `config/cpp_symbols*.txt` lists where retail
  has each copy; only the comparison tools read it.
- **Weak symbols.** Declaring a shared pointer `weak` keeps the compiler from loading it early in the delay slot of a
  branch (`bgm_unload`). This is a device; whether the original symbol was weak is not known.
- **Vectors.** A vector of four floats built in a 128-bit register (`ppacw`), 128-bit comparisons (`pceqw`, `ppach`)
  and VU0 instructions: [vu0_and_128bit.md](vu0_and_128bit.md).

## Tools for drafts

These tools found and prepared most of the matches. They are still useful for a function that has to be written again,
or as a second opinion on a source.

- **m2c.** `git clone https://github.com/matt-kempster/m2c toolchain/m2c`, then
  `python3 tools/m2c_batch.py <list of functions> build/m2c_out` writes one draft per function. `--m2c-args "OPTIONS"`
  passes options on; `--no-andor`, `--reg-vars saved` and `--no-switches --no-andor` gave other shapes that matched.
  m2c writes byte offsets on typed pointers (`p + 0x10` on an `s32 *`), which C scales again.
- **Same shape.** `python3 tools/shape_transfer.py` reuses the C of a function whose instructions are the same apart
  from symbols and constants.
- **decomp-permuter.** Clone [decomp-permuter](https://github.com/simonlindholm/decomp-permuter) to
  `~/decomp-permuter`, or set `PERMUTER_DIR`, and install what it needs with
  `sudo apt install python3-toml python3-levenshtein binutils-mips-linux-gnu`. Then run
  `python3 tools/permute_setup.py <list> <draft folder> build/permjobs`, `bash tools/permute_run.sh build/permjobs`
  and `python3 tools/permute_collect.py build/permjobs build/permout`. It ignores which symbol a relocation points to,
  so only the comparison decides.
- **Whole folders of drafts.** `bash tools/build.sh build/m2c_out` compiles and compares every draft in a folder. This
  replaces `build/matched.txt`: run `bash tools/build.sh` again before you use `tools/progress.py`.
- **Lists.** `tools/rank_families.py`, `tools/near_scan.py` and `tools/reachability.py` sort functions that have no
  matching source: by family, by distance from the retail code, by distance from the program entry.
- **objdiff.** [objdiff](https://github.com/encounter/objdiff) shows a function beside the retail code and updates
  while you edit. After a build, `python3 tools/objdiff_setup.py` writes `objdiff.json` and one retail object per
  source file; open the repository folder in the objdiff app. The same data make the progress reports that ByteMatch
  and decomp.dev read. The retail code is assembled with `-mabi=o64`, so that the 64-bit `ld` and `sd` stay single
  instructions.

## Open-source libraries inside the game

The game contains zlib 1.2.1, Lua 5.0, expat 1.95.8, newlib, libgcc, libstdc++ and libsupc++. Their original sources
exist and are in `src/lib/<name>/`. Changes against the release are marked or listed in the README of the folder.

- `python3 tools/match_library.py <source folder> "-O2 -G0" "-O2 -G8"` compiles a library with each set of options and
  lists the game functions it matches. The names go into `config/symbol_addrs.txt`.
- `python3 tools/infer_callees.py build/obj/<file>.o --write` finds library functions and data that matched code calls
  or uses. It accepts an address only if all uses agree. The names are marked `located-only`: the address is known,
  the code does not have to match, and the function counts only if it does.
- A tiny function that just calls another one can match by chance: zlib's `gzopen` once matched Lua's `expr`. Keep a
  library match only inside the part of the executable where that library lies
  ([memory-map.md](../game/memory-map.md)).
- `include/libc/` holds minimal standard headers, because the compilers come without any. They follow the game's C
  library where that shows in the code: `isspace(c)` reads newlib's table, and `jmp_buf` has 13 slots of 128 bits.
