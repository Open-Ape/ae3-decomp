# VU0 and 128-bit code

About 2,000 unmatched functions use VU0 macro instructions and about 750 compare 128-bit values. Both can be
written so that EE GCC 3.2 (build 040921) produces the retail code; these recipes come from functions that match.

## Compiler code or hand-written asm?

Look at the registers first.

- **Compiler code:** VU registers from `vf1` up, GPR temporaries `t7`, `t6`, `t5`, and `lqc2` interleaved with other
  instructions. Write it with the compiler's builtins and let GCC schedule them. These files go in `src/vu0/`, whose
  build.flags add `-mvu0-use-vf1-vf31` (without it the builtins fail with "unable to find a register to spill").
- **Hand-written:** fixed higher registers (`vf4`-`vf9`), `mfc1 $8`/`$9`, a self-contained block. Write one
  `__asm__ __volatile__` block (pointers as `"r"`, floats as `"f"`, clobbers `"$8"`, `"memory"`). Put a final `sqc2` in
  its own one-line asm: GCC then moves it into the `jr ra` delay slot as retail has it. Several are Sony libvu0
  routines (`sceVu0InterVector` and others), pasted verbatim, and they build with the default flags.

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

**Lane of a vector as a float (GetX/GetY/GetZ).** Retail has about 2,700 `sll rd,rs,0` instructions, mostly
`sll t7,a0,0` followed by `mtc1 t7,$f0`: the game's own one-line inline-asm helper that takes the low word of a
128-bit value. No compiler setting produces `sll rd,rs,0` from C (casts give `dsll32`/`dsra32`, unions go through
the stack, `vgetf` moves the register directly), so write the helper as retail had it (see
`src/vu0/0010/func_001062DC.c`):

    static inline f32 GetX(v4sf v) { f32 f; __asm__("sll %0,%1,0" : "=r"(f) : "r"(v)); return f; }

For other lanes, rotate the lane into the low word first as retail does (`prot3w` for y, `pcpyud` for z), with the
builtins, then the same `sll`. Other small helpers that retail repeats verbatim are also accepted as inline asm: the
`ppacw` pack, `pmaxw`/`pminw` clamps, and the square root `mtc1; nop; nop; sqrt.s` (14 places, fixed `$f1`).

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
add GCC options (`-fforce-addr`, `-fno-optimize-sibling-calls`, ...) for the functions that need them. Each device
is marked with a `/* matching device: ... */` comment, so the source says plainly what was needed. A device only
changes how the compiler orders or allocates the same code. A whole function written as assembly is only used for
functions the game itself had in assembly (config/original_asm.txt, such as the system-call stubs in
src/lib/sdk/991111); the game's bytes emitted as data are never a match.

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
