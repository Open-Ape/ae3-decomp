#include "common.h"

extern f32 D_00635484, D_00635488;
typedef struct { u8 on; f32 time, period, threshold; } Timer;

static inline f32 truncateFloat(f32 value)
{
    /* matching device: truncate in the floating-point unit. */
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(value));
    return value;
}

void func_00339E74(Timer *self)
{
    f32 time = self->time;
    s32 on;
    if (time != 0.0f) {
        s32 ticks = (s32)(time * D_00635484);
        f32 remaining = time - D_00635488;
        self->time = remaining;

        if (remaining <= 0.0f) {
            self->time = 0.0f;
            on = 1;
        } else {
            f32 x = ticks;
            f32 period = self->period;
            on = 1;
            if (!(x - truncateFloat(x / period) * period < self->threshold))
                on = 0;
        }
    } else {
        on = 1;
    }
    self->on = on;
}
