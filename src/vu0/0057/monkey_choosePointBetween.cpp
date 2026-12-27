/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the unit W component. */
register Vec unit asm("vf0");

struct Entry;
struct Random;

extern "C" {
extern Random gameRandom;
Vec NavTriangle_getCorner(Entry *, s32);
f32 Random_nextFloat(Random *);
f32 Random_float(Random *, f32, f32);
f32 Vector_dot(Vec, Vec);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 t) { return __builtin_mips5900_vmulf(15, a, t, a); }

static inline Vec normalize(Vec v)
{
    Vec dot = __builtin_mips5900_vmul(15, v, v, v);
    dot = __builtin_mips5900_vaddbc(11, dot, dot, 2, dot);
    dot = __builtin_mips5900_vaddbc(15, dot, dot, 4, dot);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, dot, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

/* A random point inside the triangle, kept away from its edges: each barycentric weight w becomes 0.8 w + 1/15. */
static inline Vec randomPoint(Vec a, Vec b, Vec c)
{
    f32 u = Random_nextFloat(&gameRandom);
    f32 rest = 1.0f - u;
    f32 v = Random_float(&gameRandom, 0.0f, rest);
    f32 w = rest - v;
    u *= 0.8f;
    v *= 0.8f;
    w = w * 0.8f + 0.0666666627f;
    return add(add(scale(a, u + 0.0666666627f), scale(b, v + 0.0666666627f)), scale(c, w));
}

/* Of six random points in the triangle, the one that lies most directly between the two given points. */
extern "C" Vec monkey_choosePointBetween(Entry *entry, Vec from, Vec to)
{
    Vec a = NavTriangle_getCorner(entry, 0);
    Vec b = NavTriangle_getCorner(entry, 1);
    Vec c = NavTriangle_getCorner(entry, 2);
    /* The direction to the target reuses the variable that first holds the starting point. */
    Vec ahead = randomPoint(a, b, c);
    /* The kept points are 128-bit integers, so each stays in a general register across the calls. */
    u128 best = (u128)ahead;
    Vec point = ahead;
    ahead = sub(to, ahead);
    f32 most = Vector_dot(normalize(sub(point, from)), normalize(ahead));
    for (s32 i = 0; i < 5; i++) {
        Vec next = randomPoint(a, b, c);
        u128 kept = (u128)next;
        ahead = sub(to, next);
        f32 value = Vector_dot(normalize(sub(next, from)), normalize(ahead));
        if (most < value) {
            most = value;
            best = kept;
        }
    }
    return (Vec)best;
}
