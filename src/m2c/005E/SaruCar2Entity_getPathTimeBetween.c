#include "common.h"

typedef struct Clock Clock;
struct Clock {
    struct {
        void *unused[6];
        f32 (*period)(Clock *);
    } *vt;
};

static inline f32 half_period(u8 *self)
{
    Clock *clock = **(Clock ***)(self + 0x1B4);
    return clock->vt->period(clock) * 0.5f;
}

static inline f32 reduce(f32 t, f32 period)
{
    f32 q = t / period;
    /* matching device: keep the period count in the EE floating-point unit. */
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(q));
    return t - q * period;
}

/* matching device: inline both wraps so they share the caller's FP temporaries. */
static inline __attribute__((always_inline)) f32 wrap(f32 t, f32 half)
{
    if (t < 0.0f)
        return reduce(t - half, 2.0f * half) + half;
    return reduce(t + half, 2.0f * half) - half;
}

/* The shorter way from one time on the closed path to another in seconds, negative if it leads backwards; tells how
 * far the car is ahead of the player. */
f32 SaruCar2Entity_getPathTimeBetween(u8 *self, f32 first, f32 second)
{
    f32 half = half_period(self);
    f32 from = wrap(first, half_period(self));
    f32 to = wrap(second, half_period(self));

    if (from < to) {
        if (to - from > half)
            to -= 2.0f * half;
    } else if (from - to > half) {
        from -= 2.0f * half;
    }
    return to - from;
}
