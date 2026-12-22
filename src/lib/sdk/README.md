# Sony SDK libraries (0x003C4A78-0x003C6D9C and 0x00403C10-0x00441ED0)

The PS2 runtime libraries linked into the game (libmpeg, libdma, libgraph, libpad, libmc, libsdr, libcdvd, the SIF and
kernel wrappers, ...). Many are named in `config/symbol_addrs.txt` by code hash (`tools/name_sdk_functions.py`). They
are not part of the game's own code, but they count like any other function. The second address range also holds the C
and C++ libraries, which have their own folders in `src/lib/`.

Sony's sources are not part of this repository (see LEGAL.md); the functions here are reconstructed. They need different
releases of Sony's compiler:

| Folder | Compiler and options | What is in it |
|---|---|---|
| `991111/` | 2.9-991111, `-O2` | Most of the SDK, and the kernel call stubs; see its README |
| this folder | 2.96 (`2.96-ee-001003-1`), `-O2` | Small functions. All match with 2.96, the compiler of the SDPR2 sound layer (`src/lib/sdpr2/`); most of them match with 2.9-991111 as well |
| `991111-no-gcse/`, `991111-no-gcse-align2/` | 2.9-991111, `-O2 -fno-gcse`, the second one with `-malign-loops=2` | The C library's string and memory routines with 128-bit loops: `memchr`, `memcmp`, `memcpy`, `memmove`, `memset`, `strcat`, `strcpy`, `strlen`, `strncat`, `strncmp`, `strncpy` |
| `040921-no-gcse-no-sched/` | 3.2 (040921), `-O2` without several passes (`build.flags`) | The same kind of routine: `strchr` and `strcmp` |
| `991111-01/` | 2.9-991111-01, `-O2` | Two VU projection matrices, `sceGsSyncPath`, `sceGsExecStoreImage`, a timer helper |
| `991111-cache/` | 2.9-991111 with the assembler of 3.2 (030926) | `_sceSDC` and `_sceIDC`: write back or drop a range of the data cache |
| `991111-os/` | 2.9-991111, `-Os` | `sceScfGetLanguage`, `sceScfGetTimeZone` |
| `ps2sdk/` | 2.9-991111, `-O2` | Kernel routines adapted from the PS2SDK, see below |
| `spu2-memory/` | 2.9-991111 with the assembler of 2.96 | `sceSpu2MemInit`, `sceSpu2MemQuit` |

Most of the vector library libvu0 is in `src/vu0/0040/`, and some small functions are in `src/m2c/` and `src/m2c_o2/`.
The routines that were assembly in the original program are listed in `config/original_asm.txt`: most of the kernel call
stubs have a source here, libmpeg's motion compensation and the exception and thread switch code are in `src/asm/`.

The sources under `ps2sdk/` adapt the public EE kernel routines from `sifrpc.c`, `glue.c`, and `timer.c`. The local
copies retain the upstream notices and Academic Free License 2.0. They use the project types and the declarations needed
for these routines. The four interrupt wrappers are distinguished by their target syscall numbers (-0x1a through -0x1d).
[PS2SDK source revision](https://github.com/ps2dev/ps2sdk/tree/e228ff7b61a12ad1192a49338754534362a26e58)
