/* matching device: -mvu0-use-vf1-vf31 allows the VU0 subtractions. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the zero vector (vf0 - vf0). */
register Vec unit asm("vf0");

struct Point { s128 position, delta; };

static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline f32 GetY(s128 v)
{
    f32 y;
    /* matching device: extract the rotated Y lane as a float. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(v)));
    return y;
}

static inline s128 InterleaveLow(f32 a, s128 b)
{
    s128 low;
    /* matching device: insert a float lane from an integer register. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(a), "r"(b));
    return low;
}

static inline s128 SetX(s128 v, f32 x) { return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), m2c_ee_prot3w(InterleaveLow(x, v))); }
static inline s128 SetY(s128 v, f32 y) { return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), InterleaveLow(y, v)); }
static inline s128 SetZ(s128 v, f32 z) { return m2c_ee_pcpyld(m2c_ee_prot3w(InterleaveLow(z, m2c_ee_pcpyud(v, v))), v); }

static inline s128 Negate(s128 v)
{
    Vec result = Sub(unit, unit);
    result = Sub(result, (Vec)v);
    return (s128)result;
}

static inline bool Less(f32 a, f32 b) { return a < b; }

/* Lifts every point below the floor back to height 0 and leaves it only the reversed vertical part of its motion.
   The greatest depth is tracked but never used, and the counter is always back at 0. */
extern "C" s32 func_00185838(Point *points)
{
    s32 count = 0;
    f32 deepest = 0.0f;
    for (s32 i = 0; i < 12; ++i) {
        s128 position = points[i].position;
        f32 y = GetY(position);
        if (y < 0.0f) {
            f32 depth = -y;
            /* matching device: raise and lower the counter around the comparison, as the retail code does. */
            ++count;
            bool deeper = Less(deepest, depth);
            --count;
            if (deeper)
                deepest = depth;
            points[i].position = SetY(position, 0.0f);
            points[i].delta = Negate(points[i].delta);
            points[i].delta = SetX(points[i].delta, 0.0f);
            points[i].delta = SetZ(points[i].delta, 0.0f);
        }
    }
    return count;
}
