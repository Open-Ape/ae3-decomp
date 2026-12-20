#include "common.h"

/* The vector operations and final loads at offset 12 suggest four floats. */
typedef struct { f32 x, y, z, w; } Vec;

void func_003BD338(Vec *, const Vec *, f32);
void func_003BD398(Vec *, const Vec *, const Vec *);
f32 func_003BD470(const Vec *, const Vec *);
s32 func_003C28D8(const Vec *, const Vec *, const Vec *);
s32 func_003C2B88(const Vec *, s32, const Vec *, const Vec *, f32 *, f32 *, f32, f32);

/* matching device: -fno-expensive-optimizations preserves the early hit and range checks. */
s32 func_003C3910(const Vec *origin, const Vec *delta, const Vec *other, s32 last)
{
    Vec center __attribute__((aligned(16)));
    f32 lo, hi;
    static const f32 value = 0.5f;
    s32 result;
    s32 hit = func_003C28D8(origin, delta, other);
    /* matching device: hold the half-scale address in t6 and leave t7 for the result. */
    register const f32 *ptr asm("t6") = &value;
    asm("" : "+r"(ptr));
    f32 half = *ptr;
    if (hit) {
        result = 1;
        goto done;
    }

    func_003BD338(&center, delta, half);
    func_003BD398(&center, &center, origin);
    f32 distance = __builtin_sqrtf(func_003BD470(delta, delta));
    if (!func_003C2B88(other, last, &center, delta, &lo, &hi,
                       distance + (other->w + other->w), origin->w + other->w) ||
        lo > 1.0f || hi < 0.0f)
        result = 0;
    else
        result = 1;

done:
    return result;
}
