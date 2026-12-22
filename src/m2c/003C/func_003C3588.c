#include "common.h"

/* The vector operations and final load at offset 12 suggest four floats. */
typedef struct { f32 x, y, z, w; } Vec;

void func_003BD338(Vec *, const Vec *, f32);
void func_003BD398(Vec *, const Vec *, const Vec *);
f32 func_003BD470(const Vec *, const Vec *);
s32 func_003C2B88(s32, s32, const Vec *, const Vec *, s32, s32, f32, f32);

s32 func_003C3588(s32 a, s32 b, const Vec *origin, const Vec *delta, s32 c, s32 d)
{
    /* matching device: match the alignment of the temporary vector. */
    Vec center __attribute__((aligned(16)));

    func_003BD338(&center, delta, 0.5f);
    func_003BD398(&center, &center, origin);
    return func_003C2B88(a, b, &center, delta, c, d, __builtin_sqrtf(func_003BD470(delta, delta)), origin->w);
}
