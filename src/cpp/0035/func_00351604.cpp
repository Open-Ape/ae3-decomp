#include "common.h"

/* Clamps the y lane of v to [-limit, limit]. */
typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

static inline v4si SetY(v4si v, f32 y)
{
    v4si low;
    /* matching device: replace only the Y component. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4si)__builtin_mips5900_pcpyld(hi, (v2di)low);
}

extern "C" v4si func_00351604(v4si v, f32 limit)
{
    v4si rot = __builtin_mips5900_prot3w(v);
    f32 lo = -limit;
    f32 y;
    /* matching device: extract Y after computing the lower bound. */
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(rot), "f"(lo));
    return SetY(v, (y <? limit) >? lo);
}
