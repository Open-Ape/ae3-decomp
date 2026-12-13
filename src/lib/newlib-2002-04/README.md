# newlib (CVS, 2002-04)

The game's C library is newlib (Sony's PS2 toolchain shipped it). These are newlib's own sources, from a CVS snapshot
between February and April 2002 (the files as of 2002-04-01), under the licenses in `COPYING.NEWLIB` and in each
file. The 1.10.0 release is too old (`dtoa.c` lacks `mlo = NULL`) and 1.11.0 too new (its `_REENT` macros change the
code). The 117 translation units in this directory contain retail-matched functions. Individual extracts retain the upstream routines used by the game.

- `libc/<dir>/` follow newlib's `libc/` folders (`ctype`, `errno`, `locale`, `reent`, `signal`, `stdio`, `stdlib`, `string`,
  `time`), each with the private headers its files include. Flags: `-O2 -G0 -DMALLOC_ALIGNMENT=16` (16-byte
  malloc alignment, for the EE's 128-bit loads).
- `libm/` is newlib's `libm/common` and `libm/math` in one folder (`fdlibm.h` is shared), with `-D_IEEE_LIBM` (the
  small `w_*` wrappers) and `-D_FLT_LARGEST_EXPONENT_IS_NORMAL -D_FLT_NO_DENORMALS` (the EE's FPU has no Inf, NaN or
  denormals, so `fdlibm.h` drops those checks). The retail objects call `fabs` and `fabsf` out of line. Using
  `-fno-builtin-fabs -fno-builtin-fabsf` reproduces the power, atan, atan2 and float/double argument-reduction routines.
- Compiler: EE GCC 3.2 build 030926 (`build.compiler`), like the other libraries.
- Headers: newlib's public headers are in `include/newlib/` and the freestanding headers newlib expects from GCC
  (`stddef.h` with `__need_size_t` and friends, `stdarg.h`, `limits.h`, `float.h`; the compiler packages have none)
  in `include/gcc/`. `build.flags` names them with `-I{include}/newlib -I{include}/gcc`; `tools/build.sh` replaces
  `{include}` with the staged `include/` folder.
- `stdlib/freer.c`, `reallocr.c`, `callocr.c` and `stdio/vfiprintf.c` are one-line files for the objects newlib's
  Makefiles build from `mallocr.c` and `vfprintf.c` with extra defines (`mallocr.c` itself is in `build.skip`).
  `vfiprintf.c` also renames its copies of two static functions (marked `ae3-decomp:`), so that each copy has its own
  name in `config/symbol_addrs.txt`.

The single-byte locale configuration builds with out-of-line calls to strcmp. The stdlib sources include the
single-precision conversion wrapper from strtod.c and the power-of-ten lookup from mprec.c. Other recovered
parts of those files are under src/lib/libc/. Sony's 128-bit string routines, setjmp/longjmp, the remaining
malloc implementation and locks, and isinf/isnan still require separate recovery.

Many original addresses came from the link map of a separate project that reproduced the executable's SHA-1. Compiling the upstream math kernels and resolving their relocations identified their retail addresses. Call targets distinguish otherwise identical functions.

The five added math files reproduce the April 1, 2002 snapshot byte for byte. [Upstream newlib source tree](https://github.com/mirror/newlib-cygwin/tree/d4dca0e42e10a00ec1bdcc444083e86765b15ea3/newlib)
