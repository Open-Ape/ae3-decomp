# Sg2 sound engine

The game's sound engine (music sequencer, sound effects, ADPCM streaming), named "Sg2" in its own messages, sits at
about `0x003F6118`-`0x00403C10`, right after Lua. No public source is known. 22 functions are named after the function
names in its own assert messages (`config/symbol_addrs.txt`).

It was not built like the game code but with `-O2` and small data: 98 of the executable's 115 functions that address
data through `$gp` are here. With this compiler `$gp` accesses only come out for data the file itself defines, so many
sources here define the engine's variables they use.

This folder is built with EE GCC 3.2 build 030926 (`build.compiler`) and `-O2 -G8` (`build.flags`), like Lua, zlib and
expat. `Sg2Sep_EventHandlers_command.c` matches only with this build, not with the game's 040921; all other files here match with both.

All 345 functions of the engine are matched. The ones that need no small data are partly elsewhere: in `src/m2c_o2/`
and, where `-Os` gives the same code, in `src/m2c/` and `src/auto/`.
