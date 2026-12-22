# libgcc (GCC 3.2)

The C parts of libgcc that the game links: the 64-bit integer / float conversions (`__floatdidf`, `__floatdisf`,
`__fixsfdi`, `__fixunssfdi`) and the double-precision software floating point with its GOFAST names (`dpadd`,
`dpsub`, `dpmul`, `dpdiv`, `dpcmp`, `litodp`, `dptoli`, `dptoul`, `dptofp`, `fptodp`, `fptoui`, with
`_fpadd_parts`, `__pack_d`, `__unpack_d`, ...). The EE's FPU is single precision only, so every `double` operation
in the game goes through these.

Each `.c` file here builds one object the way GCC's libgcc Makefile does (fine-grained libraries: one function per
object): it defines the Makefile's `L_<name>` macro and includes `libgcc2.c` or `fp-bit.c`, which are not compiled
on their own (`build.skip`). `libgcc2.c`, `libgcc2.h`, `longlong.h`, `fp-bit.c`, `fp-bit.h`, `machmode.h`,
`machmode.def`, `tsystem.h` and `ansidecl.h` are GCC 3.2's (gcc/ and include/ of the gcc-3.2 release), under the GPL
with the libgcc runtime exception stated in each file. `tconfig.h` stands in for the target headers GCC's build
generates (written for this project: the EE's type sizes, 32-bit words, little endian). Compiled with EE GCC 3.2 build
030926 (`build.compiler`) and `-O2 -G0 -DIN_GCC -DIN_LIBGCC2` (`build.flags`), every function here is identical to
the game's (checked by `tools/build.sh`).

Two places differ from GCC 3.2, as in Sony's build:

- Multiply and divide skip the rounding step when the target rounds toward zero, as the EE does (`tconfig.h` sets
  `ROUND_TOWARDS_ZERO`). GCC 3.3's `fp-bit.c` has exactly this test (`!ROUND_TOWARDS_ZERO && ...`); it is backported
  into `fp-bit.c` here, marked `ae3-decomp:`.
- `__pack_d` and `__unpack_d` are GCC 3.3's, built with `NO_DENORMALS` (the EE has no denormals): `fp-bit-3.3.c` and
  `fp-bit-3.3.h` are GCC 3.3's `fp-bit.c` / `fp-bit.h`, used only by `dp_pack_df.c` and `dp_unpack_df.c`.

Other libgcc functions are elsewhere: `__fixunsdfdi` in `src/lib/libc/`, `__muldi3`, `__pack_f` and `__unpack_f` in
`src/m2c_o2/0042/`, the 64-bit divisions in `src/lib/libc/divmod/` (their short entry functions in `src/m2c_o2/0042/`
and `src/lib/sdk/`), the DWARF unwinder in `src/lib/libc/`, `src/m2c_o2/0042/` and `src/m2c/0042/`.

How the addresses were found: most by code hash (`tools/name_sdk_functions.py`), the others with the link map of
AutoMoo's separate rebuild, which relinks the whole executable (pull requests 2 to 5). Each address is confirmed here,
because the function compiles to the bytes at that address.
