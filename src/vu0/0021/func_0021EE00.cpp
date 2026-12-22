// Clips a ray's parameter range against the vertical plane through two points.
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef long DoubleWords __attribute__((mode(V2DI)));

struct Ray {
    s128 start;
    s128 direction;
    f32 low;
    f32 high;
};

/* The helpers pass vectors as s128, as in func_0021B788. */

/* matching device: the vectors are passed as s128 here; the definition elsewhere takes a vector type. */
extern "C" f32 func_004748AC(s128 a, s128 b);

static inline s128 sub(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a);
}

static inline s128 cross(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vopmsub(__builtin_mips5900_vopmula((Vec)a, (Vec)b), (Vec)b, (Vec)a);
}

static inline s128 withY(s128 v, f32 y)
{
    s128 low;
    /* matching device: interleave the float y with the low half of the vector. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    DoubleWords high = __builtin_mips5900_pcpyud((DoubleWords)v, (DoubleWords)v);
    return (s128)__builtin_mips5900_pcpyld(high, (DoubleWords)low);
}

static inline s128 upAxis()
{
    /* matching device: name the hardware register that holds (0, 0, 0, 1). */
    register Vec unit asm("vf0");
    /* The two masked operations together write all four lanes: (0, 1, 0, 0). */
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return (s128)v;
}

static inline f32 absolute(f32 x)
{
    f32 result;
    /* matching device: the single-instruction absolute value. */
    asm("abs.s %0,%1" : "=f"(result) : "f"(x));
    return result;
}

/* Returns whether any of the range is left. A ray parallel to the plane keeps its range if it starts in front. */
extern "C" s32 func_0021EE00(Ray *ray, s128 from, s128 to)
{
    s128 up = upAxis();
    s128 edge = withY(sub(to, from), 0.0f);
    s128 normal = cross(up, edge);
    f32 slope = func_004748AC(normal, ray->direction);

    if (absolute(slope) < 0.000001f) {
        f32 plane = func_004748AC(normal, from);
        return plane <= func_004748AC(normal, ray->start);
    }

    f32 plane = func_004748AC(normal, from);
    f32 t = (plane - func_004748AC(normal, ray->start)) / slope;
    if (slope > 0.0f) {
        ray->low = ray->low >? t;
    } else {
        ray->high = ray->high <? t;
    }
    return ray->low < ray->high;
}
