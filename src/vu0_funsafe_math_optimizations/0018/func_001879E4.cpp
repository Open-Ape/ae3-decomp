/* matching device: -mvu0-use-vf1-vf31 enables vector operations and -funsafe-math-optimizations the min.s clamp. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline f32 Dot(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vmul(15, a, b, a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    f32 x;
    /* matching device: extract the low word of the dot product. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

struct Source;
struct Path {
    s128 position;
    s128 points[4];
    s128 unk50;
    f32 t, length;
    Source *source;
    bool last;
};

extern "C" s128 func_0018790C(const s128 *, const s128 *, const s128 *, const s128 *, f32);

static inline s128 sample(const Path *path, f32 t)
{
    return func_0018790C(&path->points[0], &path->points[1], &path->points[2], &path->points[3], t);
}

/* Length of the current curve segment from t to its end, in steps of 0.1. */
extern "C" f32 func_001879E4(Path *path, f32 t)
{
    s128 last = sample(path, t);
    f32 length = 0.0f;
    f32 step = 0.1f;
    for (f32 u = t; u < 1.0f; ) {
        u += step;
        if (u > 1.0f)
            u = 1.0f;
        s128 next = sample(path, u);
        Vec d = Sub((Vec)next, (Vec)last);
        length += __builtin_sqrtf(Dot(d, d));
        last = next;
    }
    return length;
}
