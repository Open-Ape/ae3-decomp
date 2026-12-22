# VU0 code

Functions that use the EE's VU0 in macro mode. Each folder's build.flags adds `-mvu0-use-vf1-vf31`, which turns on
EE GCC's VU0 builtins (`__builtin_mips5900_vadd`, `vmulf`, `vaddbc`, ...). Compiler-written VU0 code (registers from
vf1 up, temporaries t7/t6) is written with the builtins; hand-written code (fixed vf4-vf9, `$t0`) and Sony libvu0
routines are inline asm. See docs/contributing/vu0_and_128bit.md.
