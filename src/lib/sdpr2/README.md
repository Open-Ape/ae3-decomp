# SDPR2 sound layer (0x003C6D9C-0x003CEF80)

A sound/driver layer that names itself "SDPR2" in its debug messages ("SDPR2 LimitRange (Under) !! %d",
"SDPR2 RoundRange (Over) !! %d", ...). No public source is known.

It was built with an older compiler than the rest of the game: EE GCC 2.96 (`2.96-ee-001003-1`) at `-O2 -G0`, named
by `build.compiler` (`x2.96`, installed next to the 3.2 builds in `~/ee-toolchains/`) and `build.flags`. The sign is in
every call: GCC 2.96 never fills the delay slot of a `jal`, so the retail code always has `jal; nop`, which the 3.2
builds used for the game and the other libraries never produce. See `docs/build/toolchain.md`.

Many setters store a value after an inlined range check, `LimitRange(value, min, max)`: if the value is out of range
and debug output is on (`sdpr2_getDebugOutput() == 1`), it prints the "Under"/"Over" message, then returns the value
unchanged (`sdpr2_setSurround.c`). Written as a `static inline` function with the bounds as parameters, it reproduces the
retail code exactly, including the constant kept in a saved register; written with the constants in place it does not.

The layer ends before `0x003CEF80`: the functions from there to `0x003CF2C8` (a boot-argument parser that reads a file
from the disc, a `LoadExecPS2` wrapper, a decimal parser, a bit unpacker) allocate temporaries from `t7` downwards
and fill `jal` delay slots, so they are EE GCC 3.2 code at `-O2` and live in `src/m2c_o2/003C/`.
