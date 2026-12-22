# VU0 and 128-bit code

The EE's registers are 128 bits wide, and the game calculates with vectors on the VU0, mostly through single
instructions in the normal code (macro mode). 2,175 functions of the NTSC-U executable contain VU0 instructions, and 833
compare 128-bit values. All of them match with EE GCC; this page collects how their sources are written.

## Compiler code or hand-written asm?

Look at the registers first.

- **Compiler code:** VU registers from `vf1` up, GPR temporaries `t7`, `t6`, `t5`, and `lqc2` interleaved with other
  instructions. Write it with the compiler's builtins and let GCC schedule them. These files go in `src/vu0/`, whose
  build.flags add `-mvu0-use-vf1-vf31` (without it the builtins fail with "unable to find a register to spill").
- **Hand-written:** fixed higher registers (`vf4`-`vf9`), `mfc1 $8`/`$9`, a self-contained block. Write one
  `__asm__ __volatile__` block (pointers as `"r"`, floats as `"f"`, clobbers `"$8"`, `"memory"`). Put a final `sqc2` in
  its own one-line asm: GCC then moves it into the `jr ra` delay slot as retail has it. Several of these are routines of
  Sony's libvu0 (`sceVu0InterVector` and others). They are written here as one asm block that follows the retail
  instructions, and they build with the default flags.

## VU0 builtins

Types: `typedef float v4sf __attribute__((vector_size(16)));` (and `v4si` for integer vectors). Field masks and
broadcast fields are encoded x=1, y=2, z=4, w=8. vf0 is `register v4sf z asm("vf0");`.

- `__builtin_mips5900_vadd/vsub/vmul(mask, a, b, old)`, `vaddbc/vsubbc/vmulbc/vmaxbc/vminibc(mask, a, b, field, old)`
- `vmulf/vaddf(mask, v, float, old)`: the float goes in through `mfc1`/`qmtc2` (a constant through `lui t7`)
- `vopmula`/`vopmsub` (cross products), `vftoi0`/`vitof0` (take and return `v4sf`), `vgetf(v, field)`,
  `vpromotef(float)`, `vrinit/vrnext/vrget` (random numbers), `vrsqrt`, `vwaitq`
- `vmaxf`/`vminif` emit the I-register form, which the assembler rejects.
- The `old` argument can be the result variable itself.
- Vector arithmetic operators and vector constants do not work. Build a constant with the `ppacw` helper (see
  `src/m2c/0015/func_00153C7C.c`); decode the lanes from retail's `ppacw rd,rs,rt` = {rt.w0, rt.w2, rs.w0, rs.w2}.
- To find a builtin's signature, call it with wrong arguments and read the "incompatible type for argument N" errors.
  The names are listed by `grep -ao '[a-z_0-9]*5900_[a-z0-9_]*'` on the compiler's `cc1`.

**Lane of a vector as a float (GetX/GetY/GetZ).** Retail has about 2,800 `sll rd,rs,0` instructions, mostly
`sll t7,a0,0` followed by `mtc1 t7,$f0`: the game's own one-line inline-asm helper that takes the low word of a
128-bit value. No compiler setting produces `sll rd,rs,0` from C (casts give `dsll32`/`dsra32`, unions go through
the stack, `vgetf` moves the register directly), so write the helper as retail had it (see
`src/vu0/0010/func_001062DC.c`):

    static inline f32 GetX(v4sf v) { f32 f; __asm__("sll %0,%1,0" : "=r"(f) : "r"(v)); return f; }

For other lanes, rotate the lane into the low word first as retail does (`prot3w` for y, `pcpyud` for z), with the
builtins, then the same `sll`. Other small helpers that retail repeats verbatim are also accepted as inline asm: the
`ppacw` pack, `pmaxw`/`pminw` clamps, and the square root `mtc1; nop; nop; sqrt.s` (fixed `$f1`).

**Random numbers.** The VU0 has a random number generator (register `R`). In the Japanese version most random numbers
are drawn in place, where the later versions call `func_0036F548`. `include/random_range.h` has both forms behind one
name; use `randomRange(low, high)` or `randomUpTo(high)` and put the source into a folder whose `build.flags` have
`-mvu0-use-vf1-vf31` (`src/vu0/`), because without that flag the compiler has no VU0 register for the draw. Inside, the
draw is a `volatile` asm statement, since retail never moves anything across it:

    __asm__ volatile("vrnext.x %0,R" : "+j"(drawn));           /* a number from 1 to 2 */

Other patterns seen: a float constant read through `lui; addiu %lo(D_...); lwc1` is a float literal in .rodata, so
write the literal; if retail moves a float to VU0 only after a later call, update the float parameter in place
(`scale *= f()`) instead of a new local; an unused 16-byte frame is a dead local `v4sf tmp[1]`; `min.s` comes from
g++'s `<?` operator (C++ only).

**Single instructions with no C form.** Besides the helpers above, a one-line inline-asm helper is accepted for one
instruction that C cannot express: `plzcw` on a scalar (`src/m2c/003A/func_003ACFA0.c`), `min.s` where retail issues
it before the compiler's own `<?` would (`src/cpp/0039/func_00390908.cpp`), and the FPU-only truncation
`cvt.w.s` + `cvt.s.w`.

**Matching devices.** When no plain C or C++ form reproduces the game's instruction order or register choice, a
source may use a device: an empty asm statement (volatile, or with a `"memory"` clobber) as a scheduling barrier, a
register pin (`register T x asm("reg")`, which GCC 3.2 only honours when `x` is an operand of an asm statement), a
short asm helper for a few instructions, a `.set noreorder` line, `always_inline`, or a folder whose `build.flags`
add GCC options (`-fforce-addr`, `-fno-optimize-sibling-calls`, ...) for the functions that need them. A device only
changes how the compiler orders or allocates the same code. Most devices are marked with a `/* matching device: ... */`
comment, so the source says plainly what was needed; [workflow.md](workflow.md#matching-devices) has the rules.

**Whole functions in inline assembly.** The body of a function is a single asm block in two cases only:

- functions that the game itself had in assembly, such as the kernel call stubs (164 of the functions in
  `config/original_asm.txt`);
- about 100 vector and matrix routines, most of them in `src/m2c/003B/` and `src/vu0/0040/`. Their fixed registers
  suggest that the original was a C function around an asm block too: the compiler adds little more than the return.

The game's bytes written as data are never a match.

## 128-bit compares

`==` on a 128-bit type does not compile ("unsupported wide integer operation"). Retail's
`pceqw` / `ppach $zero` / `nor` / `sltiu` / branch comes from three forms with the same instructions but different
scheduling and registers; if one is a swap or a register off, try the others:

- (A) `__builtin_mips5900_pceqw(a, b)` on `v4si`, then `asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1")` into an
  `s32`/`s64`. The default.
- (B) builtin `pceqw`, builtin `ppach((v8hi)(__int128_t)0, (v8hi)eq)`, then `__int128_t w = (__int128_t)packed;
  u64 lo = w;` and the `nor`/`sltiu` in asm. Converting between vector modes must go through an `__int128_t`
  variable.
- (C) all four instructions in one asm.

Comparing with zero: pass `(v4si)(__int128_t)0` and GCC emits `pceqw x,$zero`. Retail `not rd,rs` (= `nor rd,rs,$0`)
needs asm text `not`; C `~` gives `nor rd,$0,rs`. A `sltu tX,zero,flag` followed by `andi 0xff` (or `xori 1`) where
two compares join is C++ `bool`: a `static inline bool` (or member such as `IsZero() { return Eq(a) && Eq(b); }`) in
a .cpp file with `extern "C"`. Several compares against constants in an `||` chain match as plain C.
`__builtin_mips5900_pand/por/pxor/pnor` take `typedef long v2di __attribute__((mode(V2DI)))`.
