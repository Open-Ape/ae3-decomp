# Toolchain

Not identified yet. What the executable shows:

- Sony SDK libraries of version 3.0.x (library version strings such as `PsIIlibmc 3020`).
- `.eh_frame` and `.jcr` sections, which point to a GCC 3.x based compiler.
- C++ (`.ctors` / `.dtors`) and VU microcode (`.vutext` and `.DVP.overlay.*` sections).

## Candidates tried

Compilers: Sony EE GCC 3.2 builds `3.2-ee-040921` and `3.2-ee-030926` from the decomp.me compiler collection
(github.com/decompme/compilers, release "compilers"). They are 32-bit Linux programs; under WSL they need the i386
C libraries (`libc6:i386 libstdc++6:i386 zlib1g:i386`), must be copied to the Linux file system (32-bit `stat`
fails on Windows drives), and need `-B<lib/gcc-lib/ee/VERSION/> -B<ee/bin/>` to find `cc1` and `as`.

2026-11-30, compared as assembly text (`-G0 -S`), not yet as bytes:

| Function | What it is | Result |
|---|---|---|
| `func_00103FE4` | C++ method: call with `this`, then virtual call at vtable offset 0x34 | identical with `-O1` (both builds); `-O2` picks a different temporary register |
| `func_00102C68` | C wrapper passing a one-word stack buffer | identical with `-O2` (both builds); `-O1` schedules differently |

| `func_0021AFB8` | loop over 0x70-byte records, tail call turned into a jump | `-O1` keeps a real call; `-O2` reduces the multiply; **`-Os` identical** |

**`-Os` reproduces all three exactly** (both builds): the C++ method, the wrapper and the loop, including register
choice (temporaries counted down from `$t7`), delay-slot filling and the multiply kept inside the loop. Working
assumption: the game was compiled with `-Os`. Which of the two builds: see the library paragraph below (040921 for the game). Still open: the `-G`
small-data threshold (none of these functions touch globals).

**Byte check:** `func_0021AFB8` (no calls, no globals, so no relocations) compiled with `-Os -G0 -c` gives `.text`
bytes identical to retail, all 92, with both builds.

**The libraries were built with `3.2-ee-030926`** (2026-12-01). The two builds differ in one place found so far:
for a parameter of type `unsigned char` (for example Lua's `luaC_link(..., lu_byte tt)`), 040921 truncates it
again inside the function (`andi a2,a2,0xff`), 030926 trusts the caller, as the library code in the game does. Built with 030926,
zlib, Lua and expat match 226 functions against 215 with 040921, and every function that matched with 040921 still
matches. The game's own code is the other way round: built with 030926, nothing new matches and 7 functions stop
matching, exactly game functions that do truncate a `char` parameter again (`func_001AC6E0`, `func_001E0444`,
`func_00266F88`, ...). So the game was compiled with 040921 (the default here) and the libraries, linked in as
prebuilt objects, with 030926 or a compiler that behaves the same. `src/lib/*/build.compiler` names `x030926`; `tools/build.sh` looks it up next to `EE_GCC_DIR`, so both
builds must be installed side by side in `~/ee-toolchains/`.

**The sound layer "SDPR2" (`0x003C6D9C`-`0x003CEF80`) was built with EE GCC 2.96** (`2.96-ee-001003-1`, decomp.me
archive `ee-gcc2.96.tar.xz`) at `-O2 -G0` (2026-12-06). Its code never fills the delay slot of a `jal` (always
`jal; nop`), which no 3.2 build does, and keeps constants such as `1` in saved registers across calls. GCC 2.96
reproduces `func_003C6DA0` exactly, `jal; nop` pairs and register choice included, where 2.9-991111 and both 3.2
builds do not. Install it next to the others as `~/ee-toolchains/x2.96` (`src/lib/sdpr2/build.compiler` names it); it
is a 32-bit Linux program like the 3.2 builds. The library's debug messages ("SDPR2 LimitRange (Under) !! %d") come
from a range check that is inlined at every use, see `src/lib/sdpr2/README.md`.
The Sony SDK libraries look built the same way: m2c drafts of the 629 unmatched SDK functions matched 13 times with
2.96 at `-O2 -G0` and once with either 3.2 build (`src/lib/sdk/`).

**Part of the Sony runtime was built with the older EE GCC 2.9-991111** (`2.9-ee-991111`, decomp.me archive
`ee-gcc2.9-991111`) at `-O2 -G0` (2026-12-07): libkernl, libcdvd, libgraph, libdma, libpad2, libmc, the SIF/RPC
wrappers, tty/deci2 and the SDK's libc pieces. Its code saves registers in 16-byte slots and fills `jal` delay
slots, where 2.96 uses 8-byte slots and never fills them, and it keeps a compare with `0xffffffff` as
`lui 0xffff; ori 0xffff` where 2.96 emits `li -1`. Install it as `~/ee-toolchains/x2.9-991111`
(`src/lib/sdk/991111/build.compiler` names it). Some newlib and libgcc routines match with 030926 at `-O2 -G0`
instead (`src/lib/libc/`).

The two VU projection matrices in `src/lib/sdk/991111-01` match with EE GCC `2.9-ee-991111-01`.
This revision reproduces the divide-delay NOPs in both routines. Extract the [compiler archive](https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.9-991111-01.tar.xz) to `~/ee-toolchains/x2.9-991111-01`. Its SHA-256 is `ed684fd98f89d36b0121caab311052089103e3b36241fcef4338cc9ea41c75b8`.

Earlier reading, kept for the record: EE GCC 3.2 reproduces retail code exactly; the two builds give the same output so far, and the two functions
match at different optimisation levels (different source files with different flags, or a slightly different source;
low addresses may be SDK library code). More, larger functions are needed.

Next step: compile small, clearly identified functions with candidate GCC 3.x EE compilers and flags until the output
matches byte for byte. Record every candidate tried here, including the ones that did not match.
