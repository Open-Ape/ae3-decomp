# Style

- Every function has a name. If the code shows that one is wrong or says too little, give it a better one. Data keeps its
  address name (`D_00123456`) until its purpose is understood.
- Mark guessed names or types with a comment saying what the guess is based on.

## Names

- Give a new name with `python3 tools/rename.py OLD NEW "reason"` (`--write` does it, a list in a file does many at once). It
  changes sources, headers, documents, file names and the lists in `config/` for all three versions, and refuses a name that is
  taken. Then build and compare what was touched ([workflow.md](workflow.md)).
- `python3 tools/names_progress.py` counts the functions that have a real name; `--write` brings the picture and the badge in
  the README up to date.
- `config/symbol_addrs.txt` holds known names. 811 Sony SDK / C library functions were named by
  `tools/name_sdk_functions.py`: 466 long ones by their code hash in PS2Recomp's symbol database alone, 345 short ones
  (`--short`) by hash, SDK release and place among the functions of the same library. Where that left two names or more,
  the text of an error message or the way the function is used decided; such a line says "and use". Names of open source
  libraries (newlib, libgcc, Lua, ...) come from their sources. Re-run splat after adding names so `asm/` uses them.
- A static function that several library files have (`setup`, `Copy`) says which of them it is: `setup_tlb`.
- The tools find a function's address from its name (`tools/symbols.py`), so a matched function counts the same
  whether it is called `func_XXXXXXXX` or has a real name.
- Calls to C library functions the compiler knows as built-ins (`memcpy`, `strcpy`, ...) can compile differently once
  they carry the real name. Where that breaks a match, the source declares the function under another name and gives the
  compiler the real one for the symbol: `int strlen_call(const char *) __asm__("strlen");`.
- Names from debug messages: the Sg2 sound engine passes the current function's name to its assert macro. A function
  that refers to exactly one such name string, used by no other function, gets that name (22 functions, listed in
  `config/symbol_addrs.txt`). Names do not change the compiled bytes, so the build cannot confirm them: name a
  function this way only when the evidence is one-to-one.
- Data that only one version of the game has carries a tag and its address there: `D_JP_006BD440`, `D_PAL_006F7860`.
  Functions of that kind have a name like all others, in `config/<version>.symbol_addrs.txt`
  ([versions.md](../build/versions.md#names-and-addresses)).
- Methods of the game objects have the class in front and then what they do: `AntLionEntity_update`. The class names come
  from the executable ([classes.md](../game/classes.md) says how certain each one is); the word behind them is the same for
  the same place in the table of virtual functions of every class (`include/game/entity.h` has the reasons).
  - `::` becomes `_`: `boss_Manager_preDraw`. If several classes have the same name, a word of ours says which of
    them it is: `BulletEntity_Cannon_update`, `Seesaw_State_in_onUpdate`.
  - `construct`, `construct_base`, `destruct`, `destruct_base`, `delete` are the copies that GCC 3 makes of constructors and
    destructors (C1, C2, D1, D2, D0). `create` allocates the object and calls the constructor. A constructor or destructor
    that is written as a class member keeps its C++ name in the source; other sources call it by the plain name.
    `config/symbol_addrs.txt` has the plain name, only one for each address (splat refuses a second one), and
    `config/cpp_symbols*.txt` the encoded one.
  - A place whose purpose is not known is called by its number (`boss_Pink_virtual_60`). Do not guess.
  - `AntLionEntity_vtable` is the table itself, from the first function on.
  - The struct of the object has the name of the class as well. `include/game/entity/` has one declaration for each of about
    100 classes; use it instead of a copy in the source, and add what you learn about a field there.
- Functions that the Lua scripts of the game call have the name the scripts use behind `script_`: `script_create_object`.
  `script_new_ent_Platform` reads the settings of `new_ent("Platform", ...)`, `script_c_ctrl_quake` runs the command
  `c_ctrl("quake", ...)`. Two sets of scripts have a `print`: that of the demos is `script_demo_print`.
- Names that are ours and stand for what the code does (`EntityTable_find`, `getPlayer`, `Timer_advance`) have the reason on
  their line in `config/symbol_addrs.txt`.
