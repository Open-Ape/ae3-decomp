# Matching workflow

1. Pick a function from `asm/` (after the split) and note its name, e.g. `func_0021AFB8`.
2. Write C or C++ for it in a file under `src/`, keeping the function name `func_0021AFB8` for now.
3. `bash tools/build.sh` and read the line for your function: `OK (matches)` or `DIFFERS (first difference at +0x..)`.
4. Compare the instructions (`ee-gcc ... -S` output against the `asm/` listing) and adjust the C until it matches.
   Typical causes: statement order, types (signed/unsigned, int/short), how a loop is written, a temporary variable.
5. Only an `OK` counts as matched. Linking the matched code into a full executable comes later.

## Drafting many functions with m2c

`git clone https://github.com/matt-kempster/m2c toolchain/m2c`, then
`python3 tools/m2c_batch.py <list of func names> build/m2c_out` writes one draft per function (m2c target
`mipsee-gcc-c`, `--valid-syntax`, using `include/common.h` and `include/m2c_macros.h`), and
`bash tools/build.sh build/m2c_out` checks them all. Drafts that match go to `src/m2c/<first 4 address digits>/`,
one file per function; they still use m2c's placeholder names and types (`M2C_FIELD`, `arg0`, `temp_v0`), which are
cleaned up by hand later.

Two things to check after a drafting pass (both cost matches on 2026-12-01):

- **Compile failures with one shared cause.** `grep -c "compile failed" build/<pass>.log`: if most drafts fail, look
  for a common error first. m2c declares every global its input uses; since `asm/` is one large file per segment,
  each draft carries hundreds of `extern` lines, and one undefined type in them (`s128` for 128-bit globals, now in
  `include/common.h`) made almost every draft fail.
- **Functions never drafted.** Compare the list of unmatched functions with the draft folders: functions that no pass
  ever drafted are the cheapest matches. On 2026-12-01, 7,853 unmatched functions had never been drafted.

## Re-drafting with other m2c options

A draft that does not match can match when m2c writes it differently. `tools/m2c_batch.py --m2c-args "OPTIONS"`
passes options to m2c; on this game these found extra matches, in this order of usefulness: `--no-andor` (no
`&&`/`||` detection), `--reg-vars saved` (one variable per saved register), `--no-switches --no-andor`.
`--void` and `--no-stack-spill` found nothing new. Check each variant with `tools/build.sh` as usual.

## Copying the C of a function with the same shape

Many functions repeat one pattern and differ only in the symbols they use and a few constants (table getters, thunks,
small wrappers). `python3 tools/shape_transfer.py` finds, for each unmatched function, matched functions whose
instructions are identical once symbols, call targets and immediates are set aside, and writes drafts to
build/shape_out that reuse their C with the names and constants swapped. Check every draft with
`tools/check_one.sh` (it compares relocation targets too) and keep only those that match. Run it again after new
matches land: each new match can serve as a template for more.

## C++: destructors

The game is partly C++. A class's destructor stores the class's vtable pointer and calls the base class's
destructor with `jal`, then returns normally; g++ never makes that call a tail jump inside a destructor, so C cannot
give the same code (it emits `j`). `python3 tools/cpp_dtors.py --write` writes such destructors as C++ under
src/cpp/ (one file per class) and their names to config/cpp_symbols.txt. Class names are placeholders made from the
vtable address (`C_006A5C50`) or, when the base class's vtable is not known, from its destructor's address
(`B_0036C308`). g++ emits a base-object (D2) and a complete-object (D1) destructor with the same code: where retail
kept one copy both names point at it, where it kept two the first is D2. The deleting destructors (D0) are matched as
C. config/cpp_symbols*.txt is read only by the comparison tools, never by splat, so these names do not rename asm/.

## Near misses: decomp-permuter

Drafts that compile but differ slightly can be searched with
[decomp-permuter](https://github.com/simonlindholm/decomp-permuter) (in Linux / WSL; it needs `toml`, `Levenshtein`
and a MIPS objdump: `sudo apt install python3-toml python3-levenshtein binutils-mips-linux-gnu`):
`python3 tools/permute_setup.py <list> <draft dir> build/permjobs`, then
`bash tools/permute_run.sh build/permjobs [seconds per function] [threads]`, then
`python3 tools/permute_collect.py build/permjobs build/permout` and `bash tools/build.sh build/permout`.
The permuter ignores which symbol a relocation points to, so only what build.sh reports OK counts.

## Near misses by hand

`bash tools/check_one.sh <file.c> --diff` compiles one file in its own temporary folder (several can run at once,
next to tools/build.sh) and shows each differing function next to the retail code (`tools/diff_func.py`). Most m2c
drafts that are 1-2 instructions off fail for one of a few reasons (on 2026-12-02, 1,048 of 1,136 such functions
were fixed this way; `tools/near_scan.py` lists them from the compiled drafts):

- **Calls through function pointers.** m2c types every function pointer as returning `int`. GCC loads the target
  into `v0` for a pointer that returns a value and into `t7` for one that returns `void`: retail `lw t7,N(t7);
  jalr t7` against `jalr v0` means the slot returns `void` (`M2C_FIELD(x, void (**)(void *), N)(x)`). Many small
  game functions are null-checked virtual calls of this shape (`if (p->m) p->m->vt[3](p->m)`).
- **Dropped parameters.** A wrapper that forwards its own arguments leaves those registers untouched, so m2c drops
  them: retail `li a1,8` against `li a0,8` means `f(a0) { g(a0, 8); }`. The EE passes arguments 5-8 in `t0`-`t3`;
  a `li t0,N` only retail has, or m2c's "unset register $t0", means a 5th argument.
- **Scaled twice.** m2c writes byte offsets on typed pointers (`p + 0x10` on an `s32 *`, `p += 4` in a walk), which C
  scales again: use `p[i]`, `p += 1` or a `(u8 *)` cast.
- **Empty varargs functions.** A function that only stores `a1`-`a3` / `t0`-`t3` into a frame is `void f(s32 a0, ...)
  {}` (a larger frame adds an unused local array: a compiled-out debug print).
- **Operand order.** When retail adds base and index the other way round, an explicit `(u8 *)p + (i << n)` or a
  separate element-pointer temp can flip it.
- **Structs passed by value.** A struct larger than 8 bytes is copied to the caller's stack and passed by address:
  retail `lq`/`sq` pairs into `0(sp)` and then `move a1,sp` before the call. m2c shows this as `f(sp, M2C_FIELD(b,
  s128 *, 0), M2C_FIELD(b, s128 *, 0x10), ...)` with an undeclared `sp`. Pass a struct of that many quadwords instead,
  through a local copy (`({ Blk2 t = *(Blk2 *)b; t; })`): passing `*(Blk2 *)b` directly lets GCC pass `b` without
  copying. The caller's unchanged first argument usually goes first (`f(arg0, copy)`). 13 functions matched this
  way on 2026-12-09 (e.g. `func_001E234C`, `func_00384324`).
- **Struct copies in the caller.** A caller that copies two quadwords to its stack and passes the stack address may
  be passing a 32-byte struct by value. In `func_00237ABC`, a local struct copy and a typed callee declaration
  reproduce the retail copy and call. Verify both the copy instructions and the argument register for each caller.
  When several branches pass the same stack address to a reference parameter, declare one local outside the branches.
  In [the selection routines](../../src/m2c/0015/selection_updates.c), each branch assigns its own name to that
  local and passes its address to `func_00362178`. For `func_00157078`, this reproduces the 64-byte retail frame.
- **Other argument kinds.** `por aN,zero,aM` is a 128-bit move (the parameter is `s128`); a constant retail puts in
  `$f12` (`mtc1 zero,$f12`) means the callee takes an `f32` there. m2c's undeclared `sp` / `sp0` is usually the
  address of a local (`s128 v = f(); g(&v);`) or a local array of the frame's size.
- **Store order and types.** m2c may list stores in emitted order with the targets swapped: reorder the statements.
  Type-based aliasing also moves loads and stores: reading a field as `void *` instead of `s32` lets it move past an
  `s32` store.
- **Control-flow forms.** A ternary min/max can compile to a different compare than retail's `movn`
  (`v = K; if (x < K) v = x;` instead); structured `for` loops with array indexing instead of m2c's `goto` loops; a
  `ret` variable instead of a tail call.
- **Argument order around a call.** Retail `move a0,sN; jal f; move a1,v0` where the C gives the reverse: declare
  `f` as returning a value (`s32`), even when the result is ignored.
- **Virtual calls through a static inline wrapper.** `static inline s32 call(Obj *o, ...) { return
  o->vtbl->fn(o, ...); }` puts the vtable in `t6` as retail does; the same call written directly gives `t7`.
- **Function-local statics.** Guard byte, initialisation, guard = 1: a `*(volatile s8 *)&guard = 1` store keeps
  retail's order. Independent stores of equal priority come out last-written-first, so write them in reverse.
- **Vector packing (`ppacw`).** Retail building a 4-float vector in a 128-bit register with `ppacw` comes from
  `__builtin_mips5900_ppacw` on `typedef int v4si __attribute__((vector_size(16)))` (floats need
  `__asm__("ppacw %0,%1,%2" ...)` for the inner packs); see `func_00153C7C`.
- **VU0 and 128-bit code** has its own page: [vu0_and_128bit.md](vu0_and_128bit.md).
- **128-bit compares.** The compiler rejects `==` on 128-bit types; retail's `pceqw` / `ppach $zero` / `nor` comes
  from `__builtin_mips5900_pceqw` plus a small asm for the pack and flag (see `func_0018D02C`, `func_001835E8`).
- **VU0 macro instructions.** With `-mvu0-use-vf1-vf31` in a folder's build.flags, EE GCC 040921 offers VU0
  builtins (`__builtin_mips5900_vadd`/`vsub`/`vmul` with a field mask, `vaddbc`/`vmulbc`, `vmulf`, ...; masks x=1, y=2,
  z=4, w=8; `register v4sf z asm("vf0")` for vf0) that the scheduler can move like retail's (notes in
  build history: `func_0016F64C` is one register swap away).
- **Virtual calls whose result is ignored.** `lw t7,N(t7); jalr t7` in retail where the C gives `v0`: declare that
  virtual `void`.
- **Tail calls that retail does not take.** A one-call wrapper with `jal` + epilogue in retail where the C gives `j`:
  declare the callee as returning a narrower type (`u8`) and `return callee();` from an `s32` function.
- **C++.** Pointer-to-member calls (the virtual flag in the low bit of the delta) and libstdc++ templates such as
  `std::vector::_M_insert_aux` appear; they match as C++ with minimal copies of the STL pieces (no STL headers ship
  with the toolchain; placement `operator new` must be declared `throw()`). See `src/cpp/`.

Solved: chained loads where retail uses two temporaries (`lw t6,8(a0); lw t7,24(t6)`) and our C reused one
(`t7`) came from code built with `-O2`, not `-Os` (around 0x003A6000 and 0x0061A000; see `src/m2c_o2/`). If a
near miss shows that pattern, try `CFLAGS="-O2 -G0" bash tools/check_one.sh <file.c>`. SDPR2 (0x003C6D9C-0x003CEF80)
was built with another compiler, EE GCC 2.96 at `-O2 -G0` (solved 2026-12-06, `src/lib/sdpr2/`): retail allocates
temporaries from v0/v1 upwards, multiplies by constants with shift/add sequences (`*44` as sll/addu/sll/subu/sll)
and leaves every `jal` delay slot as `nop`, which neither EE GCC 3.2 build does with any -O level (both allocate from
t7/t6 downwards and use the 3-operand `mult`). Also open: a
branch-likely (`bnezl`) in retail where the C gives a plain `bnez` with the same delay-slot instruction, and single
scheduling swaps of two independent instructions. Empty functions that only save `ra` in a frame (e.g.
`func_00100088`) are crtstuff assembly stubs, and `func_00100388` is a kernel syscall stub (`li v1,35; syscall`).

For the cinema handlers in `src/m2c/0011/cinema_text.c`, declaring the shared state pointer
`D_006A5A98` weak reproduced two branch-likely instructions. With an ordinary external declaration,
EE GCC speculatively loads the pointer in both delay slots. This is a matching technique for these
handlers. The original symbol binding is unknown. For the 32-byte cinema name, form a pointer to the
local copy before assigning through it. Direct initialization changes the order of the two quadword
stores relative to the argument moves. Verify the full function after either change.

## Open-source libraries inside the game

The game contains zlib 1.2.1, Lua 5.0 and expat 1.95.8. For these, the original source exists, so nothing has to be
reconstructed: `python3 tools/match_library.py <source dir> "-O2 -G0" "-Os -G0" ...` compiles it with each flag set
and lists the game functions it matches. Matched libraries go into `src/lib/<name-version>/` unmodified, with a
`build.flags` file for their flags (zlib: `-O2 -G0`) and, if needed, a `build.skip` list of files that are only
included by other files (expat's `xmltok_impl.c`), and their names into `config/symbol_addrs.txt`.
For folders that require an earlier compiler with a different assembler, `build.compiler` selects the compiler toolchain and `build.assembler` selects the sibling toolchain that supplies `ee/bin/as`. Both the single-file check and full build use these settings.

`include/libc/` holds minimal standard headers for this (the compiler ships without any). They follow the game's C
library where that shows in the code: it is newlib-based, so `ctype.h` has newlib's table macros (`isspace(c)` reads
`(_ctype_ + 1)[c]`; the table at `0x0072A3FF` has exactly newlib's values). `setjmp.h`'s `jmp_buf` is 13 128-bit slots, as
the game's code lays it out (the EE's registers are 128 bits wide). Fields that refer to the library's own
data tables are reported as "unresolved" until those tables are mapped to their game addresses.

Unresolved fields can often be checked after all:

- `tools/compare_obj.py` follows an upper address half that the compiler kept in `hi`/`lo` (or `hi1`/`lo1`) between the
  `lui` and the access, so such a pair is joined and checked like any other. A call, a multiply or a divide in between ends
  the search and the field stays unresolved.
- `tools/compare_obj.py` checks a `%hi`/`%lo` pair that points into the object's own data (a library table or string)
  by its data: it takes the address the game's instructions point to and accepts it only if the game's bytes there
  equal the object's bytes for that item. An item ends where the next item something refers to begins, after 16
  bytes, or after a string's terminating zero (the linker may order a file's strings differently). A pointer stored
  in the data (a switch jump table, a table of strings) is checked by where it points: to a known name, to the code
  position here, or to data that is compared the same way.
- A `$gp`-relative load into the object's own small data (expat's keyword strings with `-G8`) is checked the same
  way, at the address the game's instruction computes (`$gp` + offset; for a local symbol the offset in our object
  is relative to the object's own gp value in `.reginfo`).
- `%hi` and `%lo` are paired by their instructions (the register the `lui` sets and the `%lo` instruction reads),
  not by the order of the relocation entries, which the assembler sometimes writes the other way round; several
  `%hi` loads may share one `%lo`.
- `python3 tools/infer_callees.py build/obj/<library objects>.o --write` locates functions that matched code calls:
  the game's own `jal` (or tail-call `j`) at that place gives the callee's address. A callee is accepted only if all
  its call sites agree and the address is a function start. It is added to `config/symbol_addrs.txt` marked
  `located-only`: its address is known, but its code does not have to match; `tools/build.sh` reports such a
  function as "not matched yet (located only)" and counts it only if it matches. Run it again after each build until
  it locates nothing new. If it reports "not a function start" for an address that starts with a function prologue,
  the split merged that function into the one before it: add the name there by hand and re-split.
  The other way round also happens: a `switch` case that the split took for a function start (`jlabel func_...` in
  the split, no prologue, nothing calls it) shortens the function it belongs to. Declare it
  `jtbl_label_XXXXXXXX = 0xXXXXXXXX; // type:jtbl_label` in `config/symbol_addrs.txt`; `tools/symbols.py` then counts
  it as part of the function before it. (Tables of function pointers, as in expat, also show as `jlabel func_`; those
  are real functions.)
- When the split merged a run of small functions (expat's `xmlrole.c` state handlers: `doctype0`, `entity0`, ...),
  their game addresses can be guessed from the layout of our object: within one file the functions keep their
  order and, where the code matches, their spacing. Each guess is added as `located-only` and kept only if the
  function then matches; a guess that does not match is removed again.
- The same tool locates data defined in another file (for example Lua's `luaT_typenames`, used from `lapi.c`) from
  the game's `%hi`/`%lo` instructions. When the file that defines a named table is built, `tools/compare_obj.py`
  compares the whole table with the game ("data, N bytes: same as retail"), so a located table is checked too.

As of 2026-12-01 this located 286 library functions and 4 data tables. Every field of every matched function is
now checked except 3, in 2 expat functions (`initializeEncoding` and `processXmlDecl`). Their bytes match, but
`tools/build.sh` counts a function as matched only when all its relocated fields resolve, so these two are left out
of the totals until their remaining fields are located.

A match of a very small library function whose only distinguishing field is unresolved (for example a 24-byte
function that just calls a static helper) can be a coincidence: zlib's `gzopen` matched Lua's `expr` that way and was
removed. Keep library matches only inside that library's block of the executable. Of the five small library matches
that were kept on that basis, `f_call`, `luaX_error` and `expr` are now fully checked (their callees were located);
`zError` and `zcalloc` read through tables of pointers, which cannot be compared byte for byte yet.

## Functions that were assembly in the original

Some functions were never C: the EE kernel call stubs (load a call number, `syscall`, return), the C library's
string and memory routines written with 128-bit MMI instructions, a few Sony SDK routines (interrupt masking, cache
operations) and the program entry code. They are listed in `config/original_asm.txt` with their kind. Do not wrap
them in C with register variables and inline asm: they get no source file, the local split (`asm/`) stands for
them, `tools/progress.py` reports them on their own line and `tools/reachability.py` leaves them off the to-do
list. Add a function to the list only when its retail code shows it was hand-written (instructions or register use
the compiler never produces), and say so in the pull request.

## objdiff

[objdiff](https://github.com/encounter/objdiff) shows a function next to the retail code and updates as you edit,
and makes the progress reports that trackers such as ByteMatch and decomp.dev read. After `bash tools/build.sh`,
`python3 tools/objdiff_setup.py` (Linux / WSL) writes `objdiff.json` and one retail "target" object per source file
(the functions that file defines, from `asm/`; functions without source yet go into `nonmatching/` units), with our
compiled objects as the "base". Open the project folder in the objdiff app, or make a report with
`objdiff-cli report generate -p . -o build/report.json`. Its numbers agree with `tools/progress.py`.

Retail assembly is assembled with `-mabi=o64`: it keeps the register names `splat` writes and assembles the EE's
64-bit `ld`/`sd` as single instructions (the default 32-bit mode turns them into two-instruction macros, which made
some decomp-permuter targets wrong before 2026-12-03).
