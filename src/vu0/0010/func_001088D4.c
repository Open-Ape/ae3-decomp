#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* lane x as float (sll x,x,0) and the game square-root helper (mtc1; nop; nop; sqrt.s) */
static inline f32 LengthX(v4sf v)
{
    f32 x, r;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* matching device: the game divide helper (nop; nop; div.s) */
static inline f32 DivS(f32 a, f32 b)
{
    f32 r;
    __asm__("nop\n\tnop\n\tdiv.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

v4sf func_001088D4(v4sf v, f32 len) {
    v4sf d, e, s;
    f32 k;
    d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    k = DivS(LengthX(d), len) - 1.0f;
    e = __builtin_mips5900_vmulf(15, v, k, e);
    s = __builtin_mips5900_vsub(15, v, e, s);
    return s;
}
