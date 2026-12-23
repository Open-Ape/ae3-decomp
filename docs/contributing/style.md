# Style

- Unknown functions keep their address name (`func_00123456`) until their purpose is understood.
- Mark guessed names or types with a comment saying what the guess is based on.

## Names

- `config/symbol_addrs.txt` holds known names. 811 Sony SDK / C library functions were named by
  `tools/name_sdk_functions.py`: 466 long ones by their code hash in PS2Recomp's symbol database alone, 345 short ones
  (`--short`) by hash, SDK release and place among the functions of the same library. Where that left two names or more,
  the text of an error message or the way the function is used decided; such a line says "and use". Names of open source
  libraries (newlib, libgcc, Lua, ...) come from their sources. Re-run splat after adding names so `asm/` uses them.
- A static function that several library files have (`setup`, `Copy`) carries its address as well: `setup_0043F460`.
- The tools find a function's address from its name (`tools/symbols.py`), so a matched function counts the same
  whether it is called `func_XXXXXXXX` or has a real name.
- Calls to C library functions the compiler knows as built-ins (`memcpy`, `strcpy`, ...) can compile differently once
  they carry the real name; where that breaks a match, the address name is kept.
- Names from debug messages: the Sg2 sound engine passes the current function's name to its assert macro. A function
  that refers to exactly one such name string, used by no other function, gets that name (22 functions, listed in
  `config/symbol_addrs.txt`). Names do not change the compiled bytes, so the build cannot confirm them: name a
  function this way only when the evidence is one-to-one.
- Functions and data that only one version of the game has carry a tag and their address there: `func_JP_001E80D0`,
  `D_PAL_006F7860` ([versions.md](../build/versions.md#names-and-addresses)).
