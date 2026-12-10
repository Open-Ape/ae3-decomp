# newlib (CVS, 2002-04)

The game's C library is newlib (Sony's PS2 toolchain shipped it). These are newlib's own sources, from a CVS snapshot
between February and April 2002 (the files as of 2002-04-01), under the licenses in `COPYING.NEWLIB` and in each
file. The 1.10.0 release is too old (`dtoa.c` lacks `mlo = NULL`) and 1.11.0 too new (its `_REENT` macros change the
code). Only the objects whose code matches the game's are here: 109 of them, 153 functions, all reported OK by
`tools/build.sh`.

- `libc/<dir>/` follow newlib's `libc/` folders (`ctype`, `errno`, `reent`, `signal`, `stdio`, `stdlib`, `string`,
  `time`), each with the private headers its files include. Flags: `-O2 -G0 -DMALLOC_ALIGNMENT=16` (16-byte
  malloc alignment, for the EE's 128-bit loads).
- `libm/` is newlib's `libm/common` and `libm/math` in one folder (`fdlibm.h` is shared), with `-D_IEEE_LIBM` (the
  small `w_*` wrappers) and `-D_FLT_LARGEST_EXPONENT_IS_NORMAL -D_FLT_NO_DENORMALS` (the EE's FPU has no Inf, NaN or
  denormals, so `fdlibm.h` drops those checks).
- Compiler: EE GCC 3.2 build 030926 (`build.compiler`), like the other libraries.
- Headers: newlib's public headers are in `include/newlib/` and the freestanding headers newlib expects from GCC
  (`stddef.h` with `__need_size_t` and friends, `stdarg.h`, `limits.h`, `float.h`; the compiler packages have none)
  in `include/gcc/`. `build.flags` names them with `-I{include}/newlib -I{include}/gcc`; `tools/build.sh` replaces
  `{include}` with the staged `include/` folder.
- `stdlib/freer.c`, `reallocr.c`, `callocr.c` and `stdio/vfiprintf.c` are one-line files for the objects newlib's
  Makefiles build from `mallocr.c` and `vfprintf.c` with extra defines (`mallocr.c` itself is in `build.skip`).
  `vfiprintf.c` also renames its copies of two static functions (marked `ae3-decomp:`), so that each copy has its own
  name in `config/symbol_addrs.txt`.

Not here, because no revision or compiler reproduces them: Sony's own `memcpy`, `memset`, `strcmp`, ... (128-bit MMI
code), `setjmp` / `longjmp`, `locale.c`, `strtod.c`, `mprec.c` (some of its functions are in `src/lib/libc/`),
`mallocr.c`'s `_malloc_r`, `isinf` / `isnan`, the malloc locks; and in libm `ef_atan2`, `ef_pow`, `ef_rem_pio2` and
`e_rem_pio2`.

How the addresses were found: a separate project relinks the whole executable from these objects and reproduces its
SHA-1, so each function's address comes from the link map. Objects with identical code (`atof` / `atoff`, the `_r`
system-call wrappers, ...) are told apart by what they call.
