#include "common.h"

static inline f32 Min(f32 a, f32 b)
{
    /* matching device: use the EE floating-point minimum. */
    __asm__("min.s %0,%1,%2" : "=f"(a) : "f"(a), "f"(b));
    return a;
}

/* Tells how much the motion before still counts, from 1 at the start of the blending down to 0 at its end. */
extern "C" f32 MotionPlayer_getBlendWeight(u8 *self)
{
    s32 *p = *(s32 **)(self + 328);
    s32 n = p[15];

    if (n > 0) {
        f32 ratio = (f32)n / (p[14] + 1);
        f32 t = 1.0f - Min(ratio, 1.0f);
        f32 v;
        if (t < 0.6f) {
            f32 x = t * 1.6666665f;
            v = x * (x * x) * 0.6f;
        } else {
            f32 x = (t - 0.6f) * 2.5f;
            v = (x + x - x * x) * 0.39999998f + 0.6f;
        }
        return 1.0f - v;
    }
    return 0.0f;
}
