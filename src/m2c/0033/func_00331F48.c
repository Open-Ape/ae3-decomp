#include "common.h"
#include "m2c_macros.h"

f32 func_003318A0(void *, f32);
f32 func_00331D18(f32, f32);

static inline f32 Whole(f32 x)
{
    /* matching device: convert the period count in the FPU and order the constant loads. */
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(x));
    __asm__ volatile("" ::: "memory");
    return x;
}

f32 func_00331F48(void *self, f32 argf0)
{
    f32 (*curve)(f32);
    f32 progress;
    f32 angle;
    f32 delta;
    f32 shifted;
    f32 positive;
    f32 result;

    curve = M2C_FIELD(self, f32 (**)(f32), 8);
    if (curve == NULL) {
        result = M2C_FIELD(self, f32 *, 0x10);
    } else {
        progress = func_003318A0(self, argf0);
        if (M2C_FIELD(self, s32 *, 0xC) == 0) {
            delta = func_00331D18(M2C_FIELD(self, f32 *, 0x14), M2C_FIELD(self, f32 *, 0x18));
        } else {
            delta = M2C_FIELD(self, f32 *, 0x18) - M2C_FIELD(self, f32 *, 0x14);
        }
        angle = M2C_FIELD(self, f32 *, 0x14) + delta * curve(progress);
        if (angle < 0.0f) {
            shifted = angle - 3.1415927f;
            result = shifted - Whole(shifted / 6.2831855f) * 6.2831855f + 3.1415927f;
        } else {
            positive = angle + 3.1415927f;
            result = positive - Whole(positive / 6.2831855f) * 6.2831855f - 3.1415927f;
        }
    }
    return result;
}
