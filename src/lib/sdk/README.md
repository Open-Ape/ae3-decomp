# Sony SDK libraries (0x003C4A78-0x003C6D9C and 0x00403C10-0x00441ED0)

The PS2 runtime libraries linked into the game (libmpeg, libdma, libgraph, libpad, libmc, libsdr, libcdvd, the SIF and
kernel wrappers, ...). Many are named in `config/symbol_addrs.txt` by code hash. They are not part of the game's own
code and come last in priority, but they count like any other function.

They were built with EE GCC 2.96 (`2.96-ee-001003-1`) at `-O2 -G0` (`build.compiler`, `build.flags`), like the SDPR2
sound layer (`src/lib/sdpr2/`): m2c drafts of the 629 unmatched SDK functions matched 13 times with 2.96 and once with
either EE GCC 3.2 build (2026-12-06). Hand-written assembly (kernel syscall stubs, some libdma/libgraph helpers) stays
in `asm/`.

Part of the runtime matches only with the older EE GCC 2.9-991111; those functions are in `991111/`.

The sources under `ps2sdk/` adapt the public EE kernel routines from `sifrpc.c`, `glue.c`, and `timer.c`. The local copies retain the upstream notices and Academic Free License 2.0. They use the project types and the declarations needed for these routines. The four interrupt wrappers are distinguished by their target syscall numbers (-0x1a through -0x1d). [PS2SDK source revision](https://github.com/ps2dev/ps2sdk/tree/e228ff7b61a12ad1192a49338754534362a26e58)
