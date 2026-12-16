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

v4sf func_00187F04(v4sf *from, v4sf *to, f32 max)
{
    /* matching device: keep the inputs and return value live on separate VU registers. */
    register v4sf end asm("vf1") = *to;
    register v4sf start asm("vf5") = *from;
    __asm__("" : "+j"(start), "+j"(end));
    register v4sf result asm("vf4") = end;
    /* matching device: separate the difference and squared length. */
    register v4sf delta asm("vf3");
    register v4sf lengthSq asm("vf2");
    /* matching device: hold the normalized direction in vf2 */
    register v4sf direction asm("vf2");
    delta = __builtin_mips5900_vsub(15, end, start, end);
    /* matching device: hold the difference and both input vectors */
    __asm__("" : "+j"(delta), "+j"(result));
    lengthSq = __builtin_mips5900_vmul(15, delta, delta, delta);
    lengthSq = __builtin_mips5900_vaddbc(11, lengthSq, lengthSq, 2, lengthSq);
    lengthSq = __builtin_mips5900_vaddbc(15, lengthSq, lengthSq, 4, lengthSq);

    if (!(LengthX(lengthSq) < max)) {
        f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, lengthSq, 1));
        direction = __builtin_mips5900_vmulf(15, delta, inv, delta);
        /* matching device: scale the normalized direction then add the starting point */
        v4sf factor;
        register v4sf step asm("vf1");
        __asm__("qmtc2 %3,%0\n\tvmulx.xyzw %1,%4,%0x\n\tvadd.xyzw %2,%5,%1"
                : "=&j"(factor), "=&j"(step), "=j"(result)
                : "r"(max), "j"(direction), "j"(start));
    }
    return result;
}
