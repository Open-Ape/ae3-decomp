# C library and libgcc routines

C library and libgcc routines linked into the executable that are written here one by one instead of being built from
their original source files: `strtod` with its kernel `_strtod_r`, three helpers of newlib's `mprec.c` (`_b2d`, `_d2b`,
`_ulp`), libgcc's `__fixunsdfdi`, three helpers of the C++ runtime's exception handling, and parts of libgcc's DWARF
unwinder (`unwind_*.c`, `unw.h`, ...). Most of newlib is built from its source in `src/lib/newlib-2002-04/`, and
libgcc's soft-float and 64-bit conversion routines in `src/lib/libgcc-3.2/`.

The functions here match with EE GCC 3.2 build 030926 at `-O2 -G0` (`build.compiler`, `build.flags`), the settings of
the other prebuilt libraries in `src/lib/`. The string and memory routines (`memcpy`, `strlen`, `strcmp`, ...) use the
r5900's 128-bit instructions and match with other compilers; they are in `src/lib/sdk/`, in `991111-no-gcse/`,
`991111-no-gcse-align2/` and `040921-no-gcse-no-sched/`. `setjmp` and `longjmp` were assembly in the original program
and have no source here (`config/original_asm.txt`).
