# Sony SDK and libc objects built with EE GCC 2.9-991111

Part of the Sony runtime (libkernl, libcdvd, libgraph, libdma, libpad2, libmc, the SIF/RPC wrappers, tty/deci2 and the
SDK's own libc pieces such as `read`, `write` and the `iob` helpers) does not match with EE GCC 2.96, the compiler of
the files directly in `src/lib/sdk/`. It matches with the older `2.9-ee-991111` at `-O2 -G0` (`build.compiler`,
`build.flags`).

The kernel call stubs are here too, except one in `src/asm/crt0.S`. They were assembly in the original program (`config/original_asm.txt`)
and are written as C functions around the `syscall` instruction.

The signs that tell the two apart in the retail code: 991111 saves registers in 16-byte stack slots and fills the delay
slot of a `jal`, where 2.96 uses 8-byte slots and always leaves `jal; nop`; a compare with `0xffffffff` stays
`lui 0xffff; ori 0xffff` under 991111 and becomes `li -1` under 2.96. Install the compiler next to the others as
`~/ee-toolchains/x2.9-991111` (a 32-bit Linux program like the 3.2 builds; decomp.me archive `ee-gcc2.9-991111`).
