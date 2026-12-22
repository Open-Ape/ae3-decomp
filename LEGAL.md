# Legal

**Never commit** any of the following, in any form (whole, partial, compressed or encoded):

- disc images, the executables (`SCUS_975.01`, `SCES_536.42`, `SCPS_150.96`) or any other file from a game disc;
- disassembly or data extracted from the game (`asm/`, `assets/`, `linker/` and `build/` are generated locally and
  ignored by Git);
- proprietary compilers, SDKs or libraries. No script in this repository downloads any. Everyone gets the compilers
  separately and installs them outside the repository ([docs/build/building.md](docs/build/building.md)).

What the repository holds:

- tools, configuration and documentation written for this project;
- C and C++ source reconstructed from the executables, which compiles to the same machine code. It contains the
  constants, strings and jump tables that belong to its functions; the rest of the game's data is not here;
- the sources of open-source libraries that the game contains, and a few files from tools, under their own licenses
  ([THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)).

`python3 tools/check_repo.py` refuses game files, generated disassembly, binaries and local paths. Run it before every
push, or `bash tools/prepush.sh`, which also runs the build. GitHub runs it on every push and pull request.

Everyone builds from their own legally obtained copy of the game. `tools/check_baserom.py` only checks the SHA-1 of the
file you provide; nothing here downloads game files.
