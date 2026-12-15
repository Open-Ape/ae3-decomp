# Source layout

Matched code only: every function defined here compiles to the retail bytes (`tools/build.sh` checks it). Folders
named by four hex digits hold the functions whose address starts with them (`func_0045xxxx` in `0045/`). A folder's
`build.flags` (and `build.compiler`) set how its files are compiled; without one, `-Os -G0` with EE GCC 3.2 (040921).

| Folder | What is in it |
|---|---|
| `auto/` | Early matches, many functions per file |
| `m2c/` | Matches that started as m2c drafts (C), one function per file |
| `m2c_o2/` | Code built with `-O2` (C library, Sony SDK, some game modules); see its README |
| `cpp/` | C++: destructors (`tools/cpp_dtors.py`), libstdc++ templates, pointer-to-member calls |
| `vu0/` | VU0 macro code (`-mvu0-use-vf1-vf31`); see its README and docs/contributing/vu0_and_128bit.md |
| `m2c_nzd/`, `cpp_nzd/`, `vu0_nzd/` | The same as `m2c/`, `cpp/` and `vu0/`, built with `-mno-check-zero-division`: the game's divisions here have no `break 7` after them. A function goes here only when the game's own code shows that |
| `<kind>_<option>/`, `no_sibcall/` folders | The same kinds built with one extra GCC option, named after it (`m2c_fno_schedule_insns/`, `cpp_fno_strict_aliasing/`, `m2c_fno_gcse/`, `vu0_fforce_addr/`, `no_sibcall` for `-fno-optimize-sibling-calls` and so on). The folder's `build.flags` lists the options. A function goes here only when the option is what makes it match |
| `lib/` | Open-source libraries inside the game (expat, Lua, zlib) and the Sg2 sound engine |

C++ placeholder names (`C_<vtable address>`, `B_<destructor address>`) are mapped to addresses in
config/cpp_symbols.txt, which only the comparison tools read. A constructor or destructor that the game holds in
two or three copies (`C2`/`C1`, `D2`/`D1`/`D0`) is written once as a class member; that file lists each copy.

One function has one source: `tools/build.sh` fails when two files define the same `func_XXXXXXXX`, and
`tools/check_repo.py` fails on two source files with the same name.
