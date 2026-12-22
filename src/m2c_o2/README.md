# Functions built with -O2

Not everything outside `src/lib/` was compiled with the game's usual `-Os`. The functions here and in the
`m2c_o2_<options>/`, `cpp_o2*/` and `vu0_o2*/` folders are built with `-O2` (each folder's `build.flags`). Most of them
do not match with `-Os`; some match with both. They cluster in a few address ranges, which suggests separately built
modules:

- `0x003A6000`-`0x003C4A78`: small getters and accessors. With `-Os` they keep one register difference (`t7` reused
  where retail loads into `t6`, then `t7`); with `-O2` they match. The graphics packet library in the same range has its
  own folder, `src/lib/graphics/`.
- `0x003F6118`-`0x00403C10`: functions of the Sg2 sound engine. Its own folder, `src/lib/sg2/`, is also built with
  `-O2`.
- `0x00403C10`-`0x00441ED0`: some Sony SDK code, and parts of libstdc++, libsupc++, newlib and libgcc that are written
  one by one instead of being built from their original sources in `src/lib/`.
- `0x0061A000`-`0x00628000`: small virtual-call thunks with the same `t6`/`t7` pattern, and out-of-line functions of
  `std::string` and the streams.

A few others are spread over the game code. The exact borders of the modules are not known.
