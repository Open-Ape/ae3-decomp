# Legal

**Never commit** any of the following, in any form (whole, partial, compressed or encoded):

- disc images, the executables (`SCUS_975.01`, `SCES_536.42`) or any other file from the game disc;
- disassembly or data extracted from the game (`asm/`, `assets/`, `build/` are generated locally and ignored);
- proprietary compilers, SDKs or libraries (they are fetched by setup scripts into `toolchain/`, which is ignored).

What the repository holds: tools, configuration, documentation, and C/C++ source written for this project,
including the reconstructed source in `src/`, which compiles to code identical to the retail executable.
`python3 tools/check_repo.py` refuses game files, generated disassembly, binaries and local paths; run it (or
`bash tools/prepush.sh`, which also runs the build) before every push.

Everyone builds from their own legally obtained copy of the game. `tools/check_baserom.py` only checks the SHA-1
of the file you provide; nothing here downloads game files.
