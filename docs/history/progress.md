# Progress log

- 2026-11-30: repository created; skeleton, baserom check and a first splat configuration.
- 2026-11-30: first split with splat 0.50.1: about 25,000 functions in `.text`, about 200 suggested file
  boundaries. Nothing matched yet.
- 2026-11-30: toolchain: EE GCC 3.2 with `-Os` reproduces three retail functions exactly (as assembly text).
- 2026-11-30: first byte-identical function: `NavMark_clearAll` (92 bytes), EE GCC 3.2 `-Os`.
- 2026-11-30: tools/gen_trivial.py writes C for the simplest shapes (empty, return constant, one-field getters and
  setters, global reads): 2,770 functions, all reported OK by tools/build.sh (11.06 % of functions, 0.43 % of code
  bytes). Object-level comparison: relocated fields are masked until linking exists. Not yet in src/.
- 2026-11-30: more shapes (vtable-pointer stores, pointer-plus-offset, `p->a->b != 0`, clearing several fields: the
  compiler rotates the store order, which the generator undoes). 3,402 functions in `src/auto/`, all OK (13.58 %).
- 2026-11-30: tail-call wrappers (GCC 3.2 -Os keeps an empty frame around the jump): +141, 3,543 functions (14.14 %).
- 2026-11-30: m2c (mipsee-gcc, --valid-syntax) drafted 9,669 of 9,727 unmatched ordinary functions of 4-30
  instructions; 2,962 matched without edits (`src/m2c/`). Total 6,505 functions (25.96 %, 3.35 % of code bytes).
- 2026-11-30: compare_obj.py now resolves relocations like a linker (symbols are named after retail addresses):
  8,370 relocated fields checked, 0 unresolved. It found one store-order mismatch the old masking hid
  (`preference_setDefaults`), fixed. Still 6,505 functions, all OK with relocations.
- 2026-11-30: m2c_batch fills in parameters m2c leaves out (unused leading arguments kept the used ones in the
  wrong registers): +784 matches. 7,289 functions (29.09 %, 3.96 % of code bytes); 8,991 relocated fields, 0 unresolved.
- 2026-11-30: m2c_batch --no-prototypes declares callees without parameter lists (one shared prototype per chunk
  broke calls with fewer arguments): +666. 7,955 functions (31.75 %, 4.45 % of code bytes); 10,916 relocated fields.
- 2026-11-30: tools/fix_stack_locals.py declares the stack buffer m2c refers to as `sp` (size read from the original
  prologue): +97. 8,052 functions (32.14 %, 4.59 % of code bytes).
- 2026-11-30: first pass over functions of 31-100 instructions (3,011): 131 m2c drafts match as written, 34 more with
  the stack buffer. 8,217 functions (32.80 %, 5.11 % of code bytes).
- 2026-11-30: m2c_batch adds the brackets m2c leaves out of calls through function-pointer variables
  (`**p(x)` -> `(**p)(x)`): +20. 8,237 functions (32.88 %, 5.13 % of code bytes).
- 2026-11-30: decomp-permuter on the 100 closest near misses (1-2 words off), 40 s each: 37 perfect scores, 36
  confirmed by build.sh (one had a different global). 8,273 functions (33.02 %, 5.15 % of code bytes).
- 2026-11-30: decomp-permuter on the next 500 near misses (2-3 words off), 3 runs in parallel: 72 perfect scores, 42
  confirmed by build.sh (30 pointed at a different global). 8,315 functions (33.19 %, 5.18 % of code bytes).
- 2026-11-30: first pass over functions of 101-300 instructions (540): 7 m2c drafts match as written, 2 more with
  the stack buffer. 8,324 functions (33.22 %, 5.26 % of code bytes).
- 2026-12-01: re-drafted the 7,957 remaining functions of up to 100 instructions with six m2c option sets: 39 new
  matches (--no-andor 21, --reg-vars saved 15, --no-switches --no-andor 3). 8,363 functions (33.38 %, 5.33 %).
- 2026-12-01: 466 SDK / C library functions named by code hash (tools/name_sdk_functions.py, PS2Recomp's symbol
  database); the tools now look names up by address, src/ uses the names (2 files keep address names where the
  compiler treats memcpy/strcpy as built-ins), and the re-split found 11 more function starts (25,066 in total).
- 2026-12-01: decomp-permuter on the next 900 near misses (3-6 words off): 69 perfect scores, 60 confirmed.
  8,423 functions (33.60 %, 5.37 % of code bytes).
- 2026-12-01: compare_obj.py now also checks that a function is exactly as long as the original. 48 matches were
  shorter than splat's function: in every case splat had merged the next function (or alignment padding) into it,
  so the 48 function starts were added to config/symbol_addrs.txt and the executable re-split (25,114 functions).
  All 8,423 matches pass at full length (33.54 %, 5.33 % of code bytes).
- 2026-12-01: src/auto regenerated from the new split (gen_trivial.py now also accepts wrappers that jump to a
  named function): 3,555 generated functions, +11 overall. 8,434 functions (33.58 %, 5.33 % of code bytes).
- 2026-12-01: the executable contains zlib 1.2.1 and Lua 5.0 (copyright strings). tools/match_library.py located
  34 zlib functions (built with -O2); src/lib/zlib-1.2.1 holds the original sources and they build byte-identical.
  Plus 3 m2c matches among newly split functions. 8,467 functions (33.71 %, 5.56 % of code bytes).
- 2026-12-01: Lua 5.0 core from its original source: 122 functions (all -O2), in one block at 0x3E56A8-0x3F4988;
  Lua's standard libraries did not match. zlib's gzopen was a false match (same bytes as Lua's expr, its only
  distinguishing field unresolved) and was removed. 8,561 functions (34.09 %, 5.78 % of code bytes).
- 2026-12-01: decomp-permuter on the next 897 near misses (2-9 words off, drafts renamed to the SDK names first):
  54 perfect scores, 47 confirmed. 8,608 functions (34.28 %, 5.82 % of code bytes).
- 2026-12-01: the code between zlib and Lua is expat 1.95.8 (XML parser): 55 functions from its original source
  (-O2), 3 pairs of identical functions left out as ambiguous. The two unknown neighbours are sound layers named
  "SDPR2" and "Sg2" in their messages. 8,638 functions (34.40 %, 5.88 % of code bytes).
- 2026-12-01: 14 Sg2 sound-engine functions named from the function names their asserts pass (Sg2MemInit,
  Sg2MemAlloc, Sg2MemFree, the Sg2Slot* searches, ...). No change in matches (8,638).
- 2026-12-01: unresolved fields in library matches: checked by their data where they point into the library's own
  tables, and 100 called library functions located from the game's call instructions (tools/infer_callees.py,
  marked located-only). From about 300 unresolved fields in 98 functions to 49 in 18. 8,640 functions.
- 2026-12-01: the last 49 unresolved fields checked: pointer tables and switch jump tables compared by where their
  pointers go, strings compared up to their terminating zero, %hi/%lo paired by register, two data tables
  (luaT_typenames, z_errmsg) located and compared in full, and two functions the split had merged
  (luaC_callGCTM, copy_block) split off (25,116 functions). No matched function has an unchecked field. 8,640
  functions (34.40 %, 5.88 % of code bytes).
- 2026-12-01: the libraries (zlib, Lua, expat) were built with EE GCC 3.2 build 030926, the game itself with
  040921: they differ in whether an `unsigned char` parameter is truncated again inside the function. With
  030926 for src/lib (build.compiler) 11 more library functions match and none is lost; for the game code 030926
  loses 7 and gains none. 5 more callees located, 3 of which match. 8,654 functions (34.46 %, 5.96 % of code bytes).
- 2026-12-01: the game's Lua uses single-precision numbers: built with -DLUA_NUMBER=float, 55 more located Lua
  functions match, tools/match_library.py finds 80 more Lua core functions (356 in all, 0x003E5480-0x003F6118),
  and 5 more function starts the split had merged come to light. infer_callees.py also locates functions whose
  address is taken (%hi/%lo, e.g. &callallgcTM). Lua's standard libraries still do not match. 416 library
  functions match. 8,826 functions (35.13 %, 6.52 % of code bytes).
- 2026-12-01: Lua's Instruction type is 32 bits in the game (unsigned int instead of the release's unsigned long,
  which is 64 bits with EE GCC): the one changed line in src/lib/lua-5.0, marked in llimits.h; 24 more Lua
  functions match, none lost. 5 more merged functions split off (found inside longer located functions: resume,
  lua_resume, lua_getupvalue, deflateSetDictionary, ...), zlib's inflate found, external functions whose address
  is taken located (zcfree; the game supplies its own free). 8 more Sg2 functions named from their asserts
  (sh_alloc, Sg2Mod_queueBytes, ...). 464 library functions match. 8,867 functions (35.29 %, 6.81 % of code bytes).
- 2026-12-01: include/libc/ctype.h follows the game's newlib-based C library: isspace() etc. are newlib's table
  macros over _ctype_, which is located at 0x0072A3FF (its contents are exactly newlib's class bits). 5 more
  library functions match. 8,872 functions (35.31 %, 6.89 % of code bytes).
- 2026-12-01: setjmp.h's jmp_buf is 13 128-bit slots (as Lua's lua_longjmp is laid out in the game); Lua's
  LUA_MINSTACK is 40 in the game (a second marked line in src/lib/lua-5.0); 11 switch cases the split had taken
  for function starts are declared jtbl_label and counted with their function (tools/symbols.py); deflateCopy and
  deflatePrime split off. 480 library functions match. 8,883 functions (35.35 %, 6.94 % of code bytes).
- 2026-12-01: the game's Lua counts allocated bytes: lmem.c adds each l_realloc's size change to a global int and
  has a function returning it (marked additions; named D_0072C600 and luaMem_getAllocatedBytes). The counter is read through
  $gp, so Lua was built with -G4. The game's own realloc located (0x00101618). 483 library functions match.
  8,886 functions (35.36 %, 6.95 % of code bytes).
- 2026-12-01: the game's expat was built without XML_DTD (its parser structure is one pointer smaller): every
  located expat function that differed matches, none lost; 21 more expat functions located (82 in all), 2 merged
  starts split off. tools/symbols.py counts expat's table functions (jlabel in the split) as functions, and
  tools/progress.py now uses that same table. 8 fields in 4 expat functions stay unresolved (see
  docs/contributing/workflow.md). 8,902 / 25,138 functions (35.41 %, 7.04 % of code bytes).
- 2026-12-01: expat was built with -G8 (the game reads its keyword arrays through $gp); compare_obj.py checks $gp
  loads into the object's own small data by their contents (with the object's gp0 for local symbols). The split
  had merged expat's xmlrole.c state handlers into a few large blocks: their addresses were guessed from the
  object's layout and each kept only if it then matched (38 kept). 574 library functions match. 8,973 / 25,184
  functions (35.63 %, 7.47 % of code bytes).
- 2026-12-01: luaV_execute (Lua's virtual machine loop, 4 KB) matches: its only difference was the order of the
  two loads in OP_DIV; the game reads the divisor first (a marked change in lvm.c). Arith located from its call.
  compare_obj.py --unresolved lists the open fields of each function. 575 library functions match. 8,974
  functions (35.63 %, 7.55 % of code bytes).
- 2026-12-01: 54 game functions named from the __PRETTY_FUNCTION__ signature each passes (mangled with the EE g++
  and checked by demangling; see docs/game/cpp-classes.md). Re-drafting all unmatched game functions under 1 KB
  with four more m2c option sets: 24 new matches, the same 24 with every option set. 8,998 functions (35.73 %,
  7.55 % of code bytes).
- 2026-12-01: `s128` defined in include/common.h: its absence had made almost every draft of the day's passes fail to
  compile; those passes were rebuilt. m2c drafts of the 7,853 unmatched functions no pass had drafted yet: 517 new
  matches (25 of them with the stack buffer); the rebuilt option-set passes: 65 more. decomp-permuter on 240 more
  near misses: 20 perfect scores, 19 confirmed. 9,599 functions (38.12 %, 7.98 % of code bytes).
- 2026-12-02: near misses fixed by hand (tools/check_one.sh, tools/diff_func.py; patterns in
  docs/contributing/workflow.md): 182 of 219 functions that were 1-2 instructions off. The most common cause, calls
  through function pointers m2c types as returning int when they return void, was then applied to every draft with
  such a call: 710 more. 10,490 functions (41.65 %, 9.23 % of code bytes).
- 2026-12-02: tools/near_scan.py lists unmatched functions whose compiled draft has the retail size, by the number of
  instructions that differ. Fixed by hand: 471 of 493 that were 0-1 instructions off and 395 of 424 that were 2 off
  (new patterns in docs/contributing/workflow.md), plus 5 forwarded-argument fixes and 1 more permuter result.
  A decomp-permuter batch (1,472 functions) found 19 perfect scores; most of its queue was matched by hand
  first. 11,358 functions (45.10 %, 10.71 % of code bytes).
- 2026-12-02: near misses 3-4 instructions off, fixed by hand: 361 of 436 (struct returns through a hidden pointer,
  store-order permutations, structured loops). 11,719 functions (46.53 %, 11.27 % of code bytes).
- 2026-12-02: near misses 5-8 instructions off, fixed by hand: 255 of 329. 11,973 functions (47.54 %, 11.76 % of
  code bytes).
- 2026-12-02: first near misses 9+ instructions off, fixed by hand: 23.
  11,996 functions (47.63 %, 11.83 % of code bytes).
- 2026-12-02: near misses 9+ instructions off, fixed by hand and re-verified: 211. 12,207 functions (48.47 %,
  12.41 % of code bytes).
- 2026-12-02: first large functions (400-2,000 bytes) fixed by hand: 9 constructors and setup functions.
  tools/m2c_batch.py: one temporary input per process (parallel runs into one folder overwrote each other) and a
  one-by-one retry when m2c gives up on a whole chunk. 12,216 functions (48.51 %, 12.50 % of code bytes).
- 2026-12-02: 5 more large functions fixed by hand. 12,221 functions (48.53 %, 12.54 % of code bytes).
- 2026-12-02: the Sg2 sound engine was built with `-O2` (two of its functions match only that way; all 95 matched so
  far match either way): `src/lib/sg2/` with its own build.flags, 2 functions.
- 2026-12-02: Sg2 functions drafted again and checked with `-O2`, plus decomp-permuter on the closest ones: 10 more in
  `src/lib/sg2/`. 12,233 functions (48.57 %, 12.56 % of code bytes).
- 2026-12-02: every unmatched draft compiled again with `-O2`: 44 new matches, clustered in a few address ranges (Sg2 and
  modules around 0x003A6000, 0x00415000 and 0x0061A000; `src/m2c_o2/`). This also explains the `t6`/`t7` register
  difference that no `-Os` source shape could fix. With 21 earlier hand fixes that also match with `-O2` (65 in all): 12,298 functions (48.83 %, 12.64 % of code bytes).
- 2026-12-03: the -O2 ranges drafted again with three m2c option sets (9 matches), and the 524 functions no pass had
  drafted (a chunk bug in tools/m2c_batch.py, fixed on 12-02, had dropped them): 8 matches. 7 leftover copies of
  library functions (zlib, Lua) removed. 12,314 functions (48.90 %, 12.64 % of code bytes).
- 2026-12-03: 950 function starts that splat had merged into the previous function, found by comparing with reape3's
  function table and kept only where the executable confirms them (each address sits in a vtable next to pointers
  to known functions; 1,020 unconfirmed ones were left out). The split now has 26,134 functions; drafting the
  separated pieces gave 280 matches. 12,594 functions (48.19 % of the larger total, 12.81 % of code bytes).
- 2026-12-03: decomp-permuter targets assembled with the right ABI (-mabi=o64; before, ld/sd became two-instruction
  macros and most non-leaf targets were wrong), and the earlier near misses run again: 39 matches, 8 of them after
  small hand fixes (byte offsets scaled twice). tools/shape_transfer.py reuses the C of a matched function with the
  same instruction shape for unmatched ones (symbols and constants swapped, every draft checked): 230 matches.
  Progress reports go to ByteMatch (tools/upload_report.sh). 12,863 functions (49.22 %, 13.25 % of code bytes).
- 2026-12-03: decomp-permuter on near misses that had never run with correct targets: 33 matches. A shape-transfer
  fix (drop the template file's own declarations of the swapped-in symbols) gave 3 more. 12,899 functions
  (49.36 %, 13.32 % of code bytes).
- 2026-12-03: the game is partly C++. 277 complete-object destructors written as C++ (tools/cpp_dtors.py, placeholder
  class names, names for the comparison tools in config/cpp_symbols.txt). Groups of unmatched functions with one
  instruction shape (tools/shape_transfer.py now also copies C++): one function per large group matched by hand, then
  copied to the rest of its group (360 functions, among them libstdc++ std::vector::_M_insert_aux). objdiff target
  objects use the C++ names. 13,539 functions (51.81 %, 14.88 % of code bytes).
- 2026-12-03: more shape groups: libstdc++ std::_Rb_tree (map<string, ...>) and std::deque functions, calls
  through pointers to members; where siblings differ in a struct size or vtable slot, a small generator per group.
  13,702 functions (52.43 %, 15.53 % of code bytes).
- 2026-12-03: 128-bit vector packing (ppacw) through the EE builtins; one-call wrappers that keep `jal` (callee
  returns u8); more sibling groups. SDPR2 looks built with another compiler. 13,801 functions (52.81 %, 15.75 % of
  code bytes).
- 2026-12-03: destructors defined inline in headers (one copy per source file that uses them; each copy gets its
  own placeholder class), 128-bit compares (pceqw/ppach through EE builtins and a small asm), libstdc++ _Rb_tree::clear,
  and their groups. 13,925 functions (53.28 %, 15.86 % of code bytes).
- 2026-12-03: libstdc++ std::map::operator[], one-call wrappers and deleting destructors in sibling groups.
  14,027 functions (53.67 %, 15.98 % of code bytes).
- 2026-12-03: index-based and sentinel linked lists, std::for_each with a deleting functor, more sibling groups;
  EE VU0 builtins found (-mvu0-use-vf1-vf31). 14,080 functions (53.88 %, 16.12 % of code bytes).
- 2026-12-03: VU0 macro code (EE GCC's VU0 builtins with -mvu0-use-vf1-vf31, src/vu0/; hand-written blocks and libvu0
  routines as inline asm) and 128-bit compares: 26 of 32 small functions tried match. Recipes in
  docs/contributing/vu0_and_128bit.md. 14,106 functions (53.98 %, 16.16 % of code bytes).
- 2026-12-04: a fresh m2c pass over all unmatched functions with today's symbols (44 direct matches) and
  decomp-permuter on its closest drafts (64 more). 14,214 functions (54.39 %, 16.34 % of code bytes).
- 2026-12-04: decomp-permuter on the closest remaining drafts, with long runs for the boot chain: 12 matches.
  14,226 functions.
- 2026-12-05: long decomp-permuter runs on the closest drafts: 16 matches. 14,242 functions.
- 2026-12-05: m2c with three other option sets over all unmatched functions, and decomp-permuter on the closest
  new drafts: 46 matches.
- 2026-12-05: tools/shape_transfer.py again with the new matches as templates: 15 matches.
- 2026-12-05: decomp-permuter on the further-off drafts of the option re-drafts: 3 matches.
- 2026-12-05: boot-chain functions matched by hand (8, among them libstdc++ map and vector helpers), then shape
  transfer from them (4).
- 2026-12-06: 396 + 481 function starts that splat had merged into their neighbours added (an inner label, or no
  label at all, after an unconditional jump, opening its own stack frame) and the executable split again; drafts of
  the separated functions.
- 2026-12-06: drafts of the functions the second split separated: 66 matches.

### December 9, 2026

The full build of that day matched 16,413 functions. Checking its saved objects against retail identified 17 more functions (4,176 bytes) whose addresses were missing from the symbol maps.

| Source | New functions | Retail bytes |
|---|---:|---:|
| Expat XML token scanning and encoding conversion | 9 | 3,236 |
| Lua API and debug information | 5 | 756 |
| zlib `inflateSyncPoint` | 1 | 56 |
| C++ complete-object destructors | 2 | 128 |

The 15 library symbols occur at the same offsets relative to previously matched functions in their respective objects. The retail vtables at `0x006A5EB0` and `0x006B40C0` point to the complete-object destructors at `0x00166238` and `0x0036C33C`. After assigning the names, `tools/compare_obj.py` matched every byte of all 17 functions with zero unresolved relocations.

Rechecking all 12,276 saved objects retained every previously matched symbol. The resulting total is 16,430 of 27,124 functions (60.57%) and 1,395,436 of 5,399,252 code bytes (25.84%). This update changed symbol maps only and used the existing EE GCC build for verification.

Four more C++ functions matched in the same objects. The base-object constructor at `0x0015E8B4` occupies 1,452 bytes immediately before the known complete-object constructor at `0x0015EE60`. The retail output-stream vtables identify the complete and deleting destructors at `0x00625FE8` and `0x00626050` and the output-string-stream deleting destructor at `0x006269E8`. These four comparisons resolved all 146 relocation fields and added 1,884 bytes. A proposed fifth destructor failed at `+0xC` and was excluded.

Every previously matched symbol passed the saved-object recheck. The total is 16,434 of 27,124 functions (60.59%) and 1,397,320 of 5,399,252 bytes (25.88%). The next [function and code-byte milestone](../decomp-milestones.md) is 61% and 30%, respectively.

The object checker now compares mapped functions in dedicated code sections as well as the main text section. Four 32-byte virtual destructor thunks emitted by EE GCC in `std_ostringstream_destruct.o` matched at `0x00626030`, `0x006260A8`, `0x006269C8` and `0x00626B00`. Each adjusts the object pointer and jumps to its destructor. All four jump targets resolved. In two test copies of the object, changing an instruction and redirecting a relocation each caused the checker to reject the affected thunk.

The retail vtable entry at `0x006B7C50` points to `0x00626B00`. A fresh split moved the start of this routine past four bytes of leading padding. All other function starts and sizes stayed the same. Rechecking 12,276 saved EE objects retained all previous matches. The checker reported 13 additional symbol names, representing four previously uncounted addresses and 128 newly matched bytes. The updated total is **16,438 of 27,124 functions (60.60%)** and **1,397,448 of 5,399,248 bytes (25.88%)**.

Two restored C sources account for another 936 bytes. The 164-byte file-write wrapper at `0x001DC87C` came from an earlier build. Its old 236-byte split extended into the next routine at `0x001DC920`. The existing split now ends at that address, and all four relocations resolve. The 772-byte initializer at `0x0041A088` was restored with its original `-O2 -G0` settings. Its saved object matches with all 72 relocations resolved.

The checker passed all 12,278 distinct saved object paths and retained all previous matches. The new totals are **16,440 of 27,124 functions (60.61%)** and **1,398,384 of 5,399,248 bytes (25.90%)**.

### December 10 to 21, 2026

The daily steps up to December 12 are in [decomp-milestones.md](../decomp-milestones.md), with a table of the totals.

- December 12: 18,874 of 27,121 functions (69.59 %, 34.36 % of code bytes). Sources that do not match were taken out
  of the tree.
- December 13: the PAL executable `SCES_536.42` is a second target of the same sources.
- December 16: 23,103 of 27,127 functions (85.17 %, 52.62 % of code bytes) in both versions.
- December 21: 26,039 of 27,162 functions (95.87 %, 80.41 % of code bytes). 35 more function starts that the split had
  merged into their neighbours came to light.

### December 22, 2026

- NTSC-U and PAL: the last open functions, among them the largest ones. 27,120 of 27,161 functions (99.85 %, 99.83 %
  of code bytes).
- A review of the whole tree with a stricter comparison. Until then, a string, a table or a constant that a source
  defines itself was compared over its first 16 bytes only, and its address was taken from the retail code without
  checking that one item always gets the same address. Now the whole item is compared, it can have one address only,
  it has to lie in the right section, and the numbers that a function loads have to stand in the order of retail
  ([what counts as a match](../contributing/workflow.md#what-counts-as-a-match)). The review found, and all of it is
  corrected:
  - Three functions had been counted although their data was wrong: a jump table that sent four cases to the wrong
    place (`execute_stack_op`) and two texts that were cut off (`Title_run`, `slot_on_se`).
  - One had got through by a loophole: `BulletEntity_Goliac2_update` defined a second copy of a constant that retail has only once.
  - Some functions had their constants in another order than retail, because their sources were written in another
    order than the original.
  - Four functions read a variable before it was set (`SoundShop_updateGoods`, `BookShop_updateGoods`, `HobbyShop_updateGoods`,
    `WindowManager_findFree`). Their bytes were right, their C was not.
  - Lua, zlib and a part of Sg2 were built with `-G8`, not with the options used here before.
- 14 functions had been listed as assembly in the original although they are compiled code: `memchr`, `memcmp`,
  `memcpy`, `memmove`, `memset`, `strcat`, `strchr`, `strcmp`, `strcpy`, `strlen`, `strncmp` and `strncpy` of the C
  library, and `packedPixels_blend` and `I3dMatrix_isEqual` of the game. They match from C now. `perfCounters_start`, which the
  split had taken for data, is a function and matches too, and an exception handler turned out to be two.
- That made 27,135 of 27,163 functions for NTSC-U and PAL. The other 28 were assembly in the original program: libmpeg's
  motion compensation, program entry, exception handlers, `setjmp`, `longjmp`, a cache routine and a kernel call. They
  have assembly sources now, in `src/asm/`, which completes both versions.
- The Japanese version `SCPS_150.96` is the third target. It is half a year older than NTSC-U. About 26,000 of its
  functions are equal apart from addresses; the others got their older code as a branch in the same source, and what
  only this version has is in `src/jp/` ([versions.md](../build/versions.md#what-differs-in-the-japanese-version)).
  All 26,985 functions match.
- 345 more functions of Sony's libraries have their real names, among them all kernel calls. Every library fits release
  3.0 of the SDK, and the symbol database knows which names belong to it (`tools/name_sdk_functions.py --short`).
- Two clean-ups of all sources, each checked by comparing every object of the three versions before and after:
  - About 1.5 million lines are gone: declarations that a file never used and notes of failed drafts, both left over
    from the decompiler. 0.96 million lines remain.
  - About 1,500 files left out an argument or a result, because the bytes are the same either way. Where the original
    code shows the value, it is written down now.
- A review of what the sources mean, not only of the bytes they give. About 1,900 files changed:
  - 451 calls through a table of functions pass the object they belong to. Before, it only happened to lie in the right
    register.
  - A trick is gone that kept the compiler from turning a last call into a jump: the result had been declared as one byte
    although it is a pointer or a number. There is a plain form with the same code
    ([workflow.md](../contributing/workflow.md#what-changes-the-generated-code), tail calls).
  - 22 more headers in `include/` describe what many sources had each defined in their own way: colors, texts, panels, the
    clocks of motions and scenes, stages, save files, the file system, the movie player.
- The remarks of the decompiler are gone from 6,100 files.
- GCC's exception unwinder (47 functions from `0x00424510` on) has the names of its source, `unwind-dw2.c` and
  `unwind-dw2-fde.c` of GCC 3.2.

### December 27, 2026

- Every function has a name, 27,163 in NTSC-U and PAL and the 33 that only the Japanese version has. In the last published
  state 4,488 had one. A name comes from the code itself, from the functions that call it and from the texts it uses, and
  its reason stands in `config/symbol_addrs.txt`. The names that were still missing at the end, about 11,300, were all
  looked at a second time. About 9,300 functions also got a sentence that says what they do. No compiled byte changed: all
  three versions match as before.
- The sources become the files of the original again, in readable C++. 167 of the 486 files are together in
  `src/game/<area>/`, with the declarations of their classes in `include/game/<area>/`: 10,324 functions, 44 % of the
  game's own code, among them all gadgets and nearly all bosses, menus and drawing code of the screen
  ([files.md](../game/files.md)).
- 55 new pages describe how parts of the game work, from the camera and the gadgets to the stages, the saves and the
  effects of the screen ([game/README.md](../game/README.md)).
