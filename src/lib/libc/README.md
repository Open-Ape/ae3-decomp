# C library and libgcc routines

C library and libgcc routines linked into the executable that are not built from their original source: newlib's
`mprec.c` helpers (`_b2d`, `_d2b`, `_ulp`; `mprec.c` as a whole does not match), libgcc's `__fixunsdfdi`, and
other routines reconstructed one by one (exception handling, parts of libgcc's DWARF unwinder in `unw.h`, ...). The rest of newlib is built from its source in `src/lib/newlib-2002-04/`, and
the rest of libgcc's soft-float and 64-bit conversion routines in `src/lib/libgcc-3.2/`.

The functions here match with EE GCC 3.2 build 030926 at `-O2 -G0` (`build.compiler`, `build.flags`), the settings
of the other prebuilt libraries in `src/lib/`. Some libc functions in the same address range match only with
2.9-991111 instead; those are in `src/lib/sdk/991111/`. Functions whose retail code uses r5900 multimedia
instructions written as inline assembly in the original source (`memchr`, `memcmp`, `memset`, ...) stay in `asm/`.
