#include "common.h"

static inline f32 reduce_period(f32 value, f32 period) {
    f32 q = value / period;
    // Use the EE floating-point conversion mode for the period count.
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(q));
    return value - q * period;
}

static inline __attribute__((always_inline)) f32 wrap_angle(f32 angle) {
    if (angle < 0.0f) {
        return reduce_period(angle - 3.1415927f, 6.2831855f) + 3.1415927f;
    }
    return reduce_period(angle + 3.1415927f, 6.2831855f) - 3.1415927f;
}

f32 func_00312588(f32 angle) {
    return wrap_angle(angle);
}

f32 func_003363D4(f32 angle) {
    return wrap_angle(angle);
}

f32 func_00377CB8(f32 angle) {
    return wrap_angle(angle);
}

static inline __attribute__((always_inline)) f32 angle_delta(f32 first, f32 second) {
    f32 from = wrap_angle(first);
    f32 to = wrap_angle(second);
    if (from < to) {
        if (to - from > 3.1415927f)
            to -= 6.2831855f;
    } else if (from - to > 3.1415927f) {
        from -= 6.2831855f;
    }
    return to - from;
}

f32 func_00372090(f32 first, f32 second) {
    return angle_delta(first, second);
}

f32 func_00377AF4(f32 first, f32 second) {
    return angle_delta(first, second);
}

f32 func_0037E4EC(f32 first, f32 second) {
    return angle_delta(first, second);
}

f32 func_00383430(f32 first, f32 second) {
    return angle_delta(first, second);
}

/* This variant subtracts before adjusting the result by one revolution. */
f32 func_00331D18(f32 first, f32 second) {
    f32 from = wrap_angle(first);
    f32 to = wrap_angle(second);
    f32 delta = to - from;
    if (delta >= 0.0f) {
        if (delta > 3.1415927f)
            delta -= 6.2831855f;
    } else if (delta < -3.1415927f) {
        delta += 6.2831855f;
    }
    return delta;
}
