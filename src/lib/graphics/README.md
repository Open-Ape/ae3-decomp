# Graphics packet library (0x003ACxxx-0x003BDxxx)

Small GS and DMA helpers the game calls while building its display lists: register packers (`RGBAQ`, `XYZ`-style values
put together from separate arguments) and the steps that write DMA tags and walk a packet chain. No public source is
known and the original names are not in the executable.

It was built with EE GCC 3.2 build 030926 (`build.compiler`) at `-O2` (`build.flags`), the compiler and level of most
other libraries in `src/lib/`, and not with the game's own 040921 at `-Os`. Every function here matches with these
settings, and 31 of the 76 files directly in this folder match with 040921 neither at `-O2` nor at `-Os`. The sign in
the retail code: 030926 trusts the caller to have extended `int` arguments, so the code keeps explicit
`move`/`daddu aN,aN` extensions that 040921 folds away, and the loops show `-O2`'s loop-invariant hoisting. Three
folders add options for single functions: `no_strict_aliasing/`, `no_schedule_insns/` and `fixed_a1/`.

Where this library starts and ends is not known. Other functions in the same address range match with the game's
compiler and are in `src/m2c/`, `src/m2c_o2/` and `src/auto/`.
