#include "common.h"

/* Lane i of v as a float: out-of-line copy of the game's element helper (see src/vu0/0039/func_003900B8.cpp). */
f32 func_0044BD5C(u128 v, s32 i)
{
    u128 t;
    f32 f;
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(v));
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}
