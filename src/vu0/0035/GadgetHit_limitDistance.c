#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: VU constant */
register v4sf vz asm("vf0");

/* matching device: lane x as float (sll x,x,0) and the game square-root helper (mtc1; nop; nop; sqrt.s) */
static inline f32 LengthX(v4sf v)
{
    f32 x, r;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* Clamps the contact point to the specified distance from the middle of the blow before reporting the hit. */
v4sf GadgetHit_limitDistance(void *self, v4sf position, v4sf center, f32 max)
{
    /* matching device: keep both inputs live on the short path */
    register v4sf b asm("vf4") = position;
    register v4sf a asm("vf5") = center;
    __asm__("" : "+j"(a), "+j"(b));
    /* matching device: keep the difference, length and result in separate VU registers */
    register v4sf r asm("vf4") = b;
    register v4sf d asm("vf3");
    register v4sf l asm("vf2");
    /* matching device: hold the normalized direction in vf2 */
    register v4sf n asm("vf2");
    d = __builtin_mips5900_vsub(15, b, a, d);
    /* matching device: preserve the short path result across the length test */
    __asm__("" : "+j"(d), "+j"(r));
    l = __builtin_mips5900_vmul(15, d, d, l);
    l = __builtin_mips5900_vaddbc(11, l, l, 2, l);
    l = __builtin_mips5900_vaddbc(15, l, l, 4, l);
    int longer = 1;
    if (!(LengthX(l) > max))
        longer = 0;
    if ((u8)longer) {
        n = __builtin_mips5900_vmulf(15, d, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, l, 1)), n);
        /* matching device: scale the normalized direction then add the center */
        register v4sf factor asm("vf3");
        register v4sf step asm("vf1");
        __asm__("qmtc2 %3,%0\n\tvmulx.xyzw %1,%4,%0x\n\tvadd.xyzw %2,%5,%1"
                : "=&j"(factor), "=&j"(step), "=j"(r)
                : "r"(max), "j"(n), "j"(a));
    }
    return r;
}
