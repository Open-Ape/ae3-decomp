/* matching device: folder uses -Os -G0 -mvu0-use-vf1-vf31 -fno-optimize-sibling-calls to preserve the call and scheduling pattern. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));

static inline u128 SetY(u128 point, f32 y)
{
    Words lo;
    /* matching device: replace the second word while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(point));
    Double hi = __builtin_mips5900_pcpyud((Double)point, (Double)point);
    return (u128)__builtin_mips5900_pcpyld(hi, (Double)lo);
}

static inline f32 X(Vec v)
{
    f32 x;
    /* matching device: extract the low word without spilling to memory. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline Vec Sum(Vec v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

static inline Vec Sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec Mul(Vec a, Vec b)
{
    return __builtin_mips5900_vmul(15, a, b, a);
}

s128 NavTriangle_getCorner(u16 **, s32);
s128 MonkeyGround_find(void *, s128);

/* Puts a point on the plane of the given triangle of the walking map and then finds the ground there; without a
 * triangle it is the plain search. */
s128 MonkeyGround_findOnTriangle(void *out, s128 point, u16 **triangle)
{
    if (triangle) {
        s128 p = NavTriangle_getCorner(triangle, 0);
        s128 q = NavTriangle_getCorner(triangle, 1);
        s128 r = NavTriangle_getCorner(triangle, 2);
        Vec a = Sub((Vec)q, (Vec)p);
        Vec b = Sub((Vec)r, (Vec)q);
        Vec normal = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
        Vec d = Sum(Mul(normal, (Vec)p));
        Vec v = Mul(normal, (Vec)point);
        f32 y = X((Vec)__builtin_mips5900_prot3w((Words)normal));
        f32 z = X((Vec)__builtin_mips5900_pcpyud((Double)v, (Double)(u128)0));
        point = SetY(point, (X(d) - X(v) - z) / y);
    }
    return MonkeyGround_find(out, point);
}
