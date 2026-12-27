#include "common.h"

/* as src/m2c/0031/angle_wrap.c */
static inline f32 reduce_period(f32 value, f32 period) {
    f32 q = value / period;
    /* matching device: cvt.w.s/cvt.s.w asm helper (EE float-to-int truncation as in angle_wrap.c) */
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(q));
    return value - q * period;
}

static inline __attribute__((always_inline)) f32 wrap_angle(f32 angle) {
    if (angle < 0.0f) {
        return reduce_period(angle - 3.1415927f, 6.2831855f) + 3.1415927f;
    }
    return reduce_period(angle + 3.1415927f, 6.2831855f) - 3.1415927f;
}

typedef struct {
    u8 pad0[0x54];
    f32 angle;
    f32 speed;
} Spinner;

/* Advances the stored angle by a quarter degree each frame during release and always returns zero to stay in this state. */
s32 PlayerCaught_updateRelease(Spinner *self)
{
    f32 *p = &self->angle;
    *p = wrap_angle(*p + self->speed * 0.00436332263f);
    return 0;
}
