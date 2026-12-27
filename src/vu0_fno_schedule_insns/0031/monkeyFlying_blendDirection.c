/* matching device: -fno-schedule-insns keeps the vector transfers and scalar loads in order. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: the constant vector supplies zero and a unit W. */
register v4sf unit asm("vf0");

static inline v4sf sumXYZ(v4sf v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

static inline f32 getX(v4sf v)
{
    f32 x;
    /* matching device: move the low word without converting the float. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* Turns a direction part of the way to another one; if they are nearly opposite, it turns sideways first. */
s128 monkeyFlying_blendDirection(s128 from, s128 to, f32 t)
{
    v4sf b, a;
    /* matching device: transfer both vectors in argument order. */
    asm("qmtc2.ni %2,%0\n\tqmtc2.ni %3,%1"
                 : "=j"(a), "=&j"(b) : "r"(from), "r"(to));

    v4sf products = __builtin_mips5900_vmul(15, a, b, a);
    if (getX(sumXYZ(products)) < -0.707f) {
        v4sf up = __builtin_mips5900_vsub(13, unit, unit, b);
        up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
        v4sf cross = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, up), up, a);
        v4sf squares = __builtin_mips5900_vmul(15, cross, cross, cross);
        f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sumXYZ(squares), 1));
        b = __builtin_mips5900_vmulf(15, cross, inv, cross);
    }

    v4sf rhs = __builtin_mips5900_vmulf(15, b, t, b);
    v4sf lhs = __builtin_mips5900_vmulf(15, a, 1.0f - t, a);
    return (s128)__builtin_mips5900_vadd(15, lhs, rhs, lhs);
}
