# newlib (CVS, 2002-04)

The game's C library is newlib (Sony's PS2 toolchain shipped it). These are newlib's own sources, from a CVS snapshot
between February and April 2002 (the files as of 2002-04-01), under the licenses in `COPYING.NEWLIB` and in each file.
The 1.10.0 release is too old (`dtoa.c` lacks `mlo = NULL`) and 1.11.0 too new (its `_REENT` macros change the code).
All 117 source files that are compiled here contain functions of the game. Some are extracts that keep only the upstream
routines the game uses.
[Upstream newlib source tree](https://github.com/mirror/newlib-cygwin/tree/d4dca0e42e10a00ec1bdcc444083e86765b15ea3/newlib)

- `libc/<dir>/` follow newlib's `libc/` folders (`ctype`, `errno`, `locale`, `reent`, `signal`, `stdio`, `stdlib`,
  `string`, `time`), each with the private headers its files include. Flags: `-O2 -G0 -DMALLOC_ALIGNMENT=16` (16-byte
  malloc alignment, for the EE's 128-bit loads).
- `libm/` is newlib's `libm/common` and `libm/math` in one folder (`fdlibm.h` is shared), with `-D_IEEE_LIBM` (the small
  `w_*` wrappers) and `-D_FLT_LARGEST_EXPONENT_IS_NORMAL -D_FLT_NO_DENORMALS` (the EE's FPU has no Inf, NaN or
  denormals, so `fdlibm.h` drops those checks). The retail objects call `fabs` and `fabsf` out of line. Using
  `-fno-builtin-fabs -fno-builtin-fabsf` reproduces the power, atan, atan2 and float/double argument-reduction routines.
- Compiler: EE GCC 3.2 build 030926 (`build.compiler`), like the other libraries.
- Headers: newlib's public headers are in `include/newlib/` and the freestanding headers newlib expects from GCC
  (`stddef.h` with `__need_size_t` and friends, `stdarg.h`, `limits.h`, `float.h`; the compiler packages have none) in
  `include/gcc/`. `build.flags` names them with `-I{include}/newlib -I{include}/gcc`; `tools/build.sh` replaces
  `{include}` with the staged `include/` folder.
- `stdlib/freer.c`, `reallocr.c`, `callocr.c` and `stdio/vfiprintf.c` are one-line files for the objects newlib's
  Makefiles build from `mallocr.c` and `vfprintf.c` with extra defines (`mallocr.c` itself is in `build.skip`).
  `vfiprintf.c` also renames its copies of two static functions (marked `ae3-decomp:`), so that each copy has its own
  name in `config/symbol_addrs.txt`.
- The single-byte locale configuration builds with out-of-line calls to `strcmp` (`-fno-builtin-strcmp`). `strtodf.c` is
  the single-precision wrapper from `strtod.c`, `mprec_log10.c` the power-of-ten lookup from `mprec.c`.

The rest of the C library has sources elsewhere:

- `strtod` and three helpers of `mprec.c` in `src/lib/libc/`
- the other helpers of `mprec.c`, `_malloc_r` with its locks, `isinf` and `isnan` in the folders `0042/` and `0043/` of
  `src/m2c_o2/` and `src/m2c/`
- the string and memory routines with 128-bit loops (`memcpy`, `strlen`, `strcmp`, ...) in `src/lib/sdk/`

`setjmp` and `longjmp` were assembly in the original program and have no source here (`config/original_asm.txt`).

Many addresses were found with the link map of AutoMoo's separate rebuild, which relinks the whole executable (pull
requests 2 to 5). Each is confirmed here, because the function compiles to the bytes at that address. The math kernels were
found by comparing the compiled code; call targets tell otherwise identical functions apart.
