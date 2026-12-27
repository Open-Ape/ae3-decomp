#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* lane x as float (sll x,x,0) */
static inline f32 GetX(v4sf v)
{
    f32 x;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 Dot(v4sf a, v4sf b)
{
    v4sf d = __builtin_mips5900_vmul(15, a, b, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return GetX(d);
}

/* true when dir is (almost) parallel to one of the n unit vectors at the start of the scratchpad */
s32 mgsPlayer_isKnownNormal(v4sf dir, s32 n)
{
    v4sf *p = (v4sf *)0x70000000;
    s32 i;

    for (i = 0; i < n; i++) {
        if (Dot(dir, *p) > 0.9999f)
            return 1;
        p++;
    }
    return 0;
}
