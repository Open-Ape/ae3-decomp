/* matching device: -fno-schedule-insns preserves the order of the scalar operations. */
#include "common.h"

/* Layout inferred from the quadratic coefficients and duration stored by this routine. */
typedef struct {
    u8 pad[0xC];
    s32 elapsed;
    f32 quadratic, linear, start, duration;
    s32 state;
    s8 mode;
} Motion;

void func_0017EB50(Motion *motion, s32 mode, f32 start, f32 end, f32 height, f32 gravity)
{
    motion->mode = mode;
    f32 delta = end - start;
    motion->elapsed = 0;
    f32 slope = delta - (-0.1f);
    motion->start = start;
    motion->state = 0;
    f32 t = (delta - slope) / (-0.2f);
    f32 quadratic = -0.1f;
    f32 rate = height / (t * (-0.1f) * t + slope * t - delta * t);
    /* matching device: keep the quotient in the incoming height register. */
    asm volatile("" :: "f"(rate));
    /* matching device: reuse the coefficient register for the scaled value. */
    asm("mul.s %0,%1,%0" : "+f"(quadratic) : "f"(rate));
    motion->quadratic = quadratic;

    f32 linear = delta - quadratic;
    motion->linear = linear;
    f32 twice = 2.0f * quadratic;
    f32 peakTime = -linear / twice;
    f32 term = quadratic * peakTime;
    f32 peak = term * peakTime + linear * peakTime;
    f32 drop = peak - delta;
    f32 left = (peak + peak) / gravity;
    f32 right = (drop + drop) / gravity;
    /* matching device: form both quotients before taking either root. */
    asm("" : "+f"(left), "+f"(right));
    motion->duration = __builtin_sqrtf(left) + __builtin_sqrtf(right);
}
