// Moves from one point to another through the mesh. When the move stops at a triangle, the result is pulled `margin`
// towards that triangle's centre. The triangle is stored in `out` when it is given.
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef long DoubleWords __attribute__((mode(V2DI)));

struct Triangle;

extern "C" {
s128 func_0021BEA8(Triangle *, s128 from, s128 to, Triangle **hit, bool *flag);
s128 func_0021B468(Triangle *);   // centre
f32 func_004748AC(s128, s128);    // dot product
}

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: take the low word of a quadword as a float. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getZ(s128 v)
{
    return getX((s128)__builtin_mips5900_pcpyud((DoubleWords)v, (DoubleWords)(s128)0));
}

static inline bool differsXZ(s128 p, s128 a, s128 b)
{
    return !((getX(p) == getX(a) && getZ(p) == getZ(a)) || (getX(p) == getX(b) && getZ(p) == getZ(b)));
}

static inline s128 sub(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a);
}

static inline s128 add(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a);
}

static inline s128 scale(s128 a, f32 s)
{
    return (s128)__builtin_mips5900_vmulf(15, (Vec)a, s, (Vec)a);
}

static inline s128 normalize(s128 v)
{
    /* matching device: name the hardware register that holds (0, 0, 0, 1). */
    register Vec unit asm("vf0");
    Vec d = __builtin_mips5900_vmul(15, (Vec)v, (Vec)v, (Vec)v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, (Vec)v, inverse, d);
    return (s128)d;
}

extern "C" s128 func_0021BF58(Triangle *self, s128 from, s128 to, f32 margin, Triangle **out)
{
    /* matching device: one struct for both outputs fixes their stack order. */
    struct {
        bool flag;
        Triangle *hit;
    } found;
    found.hit = 0;
    found.flag = false;
    s128 point = func_0021BEA8(self, from, to, &found.hit, &found.flag);
    s128 result = point;
    if (differsXZ(point, from, to) && found.hit) {
        s128 centre = func_0021B468(found.hit);
        s128 direction = normalize(sub(point, func_0021B468(found.hit)));
        s128 delta = sub(point, func_0021B468(found.hit));
        result = add(centre, scale(direction, __builtin_sqrtf(func_004748AC(delta, delta)) - margin));
    }
    if (out)
        *out = found.hit;
    return result;
}
