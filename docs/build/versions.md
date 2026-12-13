# Game versions

The repository holds one source tree for two releases of the game. Each release has its own executable check, split,
comparison results and progress numbers.

| Version | Region | `VERSION` | Notes |
|---|---|---|---|
| v1.00 | NTSC-U | `SCUS_975.01` (default) | built 2005-12-16; names in the repository carry its addresses |
| v1.00 | PAL (En, Fr, De, Es, It) | `SCES_536.42` | built 2006-02-21 |

The PAL executable was built from the same code with the same compiler: all but 19 of the 27,121 NTSC-U functions are
in it unchanged, at other addresses. The 19 functions that differ set up the 50 Hz video mode and a few PAL-only
details.

## Names and addresses

A name such as `func_00159B68` or `D_00635470` is the NTSC-U address of the function or object, in every version.
For PAL the tools move the name to its PAL address:

- `config/SCES_536.42.map.txt` holds the offsets, written by `python3 tools/version_map.py SCES_536.42` from the two
  executables (functions are found by their code with the address fields masked, data by the address fields of equal
  functions).
- `config/SCES_536.42.symbol_addrs.txt` places the functions that differ.

So `func_00159B68` is compared at 0x00159B68 in NTSC-U and at 0x00159C88 in PAL, from the same source file.

## Working on PAL

```
cp /path/to/SCES_536.42 baserom/
VERSION=SCES_536.42 python3 tools/check_baserom.py
VERSION=SCES_536.42 python3 tools/version_symbols.py      # names for the split: build/SCES_536.42/symbol_addrs.txt
python3 -m splat split config/SCES_536.42.yaml            # writes build/SCES_536.42/asm (not committed)
VERSION=SCES_536.42 bash tools/build.sh                   # compares every function with the PAL executable
VERSION=SCES_536.42 bash tools/check_one.sh src/m2c/0015/func_00159B68.c --diff
VERSION=SCES_536.42 python3 tools/progress.py
```

The NTSC-U split (`asm/`) must exist first: the PAL names are taken from it. `tools/build.sh` for PAL reuses the
NTSC-U objects in `build/obj` for every file that is the same in both versions, so run the NTSC-U build first; the PAL
pass then takes a few minutes. `tools/prepush.sh` checks NTSC-U and then every other version whose executable and
split are present.

## Code that differs

A function that is not the same in both versions keeps one source file. The PAL lines are selected with the macro the
build defines for that version:

```c
void func_00159BEC(void) {
#ifdef VERSION_SCES_53642
    func_00159C04(4);
#else
    func_00159C04(2);
#endif
}
```

The file must report OK for both versions. Use the macro only where the retail code really differs.

A function whose PAL code has another size or start needs a line in `config/SCES_536.42.symbol_addrs.txt`; a function
that exists only in PAL gets its name there too.
