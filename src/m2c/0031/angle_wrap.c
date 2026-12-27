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

/* Brings an angle in radians into the range from -pi to pi. */
f32 hugeSpecter_wrapAngle(f32 angle) {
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

/* The shorter turn from one angle to another in radians; tells an aiming cannon to which side it has to turn. */
f32 cannon_angleDifference(f32 first, f32 second) {
    return angle_delta(first, second);
}

/* The shortest turn from the first angle to the second in radians; used when the giant Specter begins to turn. */
f32 hugeSpecter_angleDifference(f32 first, f32 second) {
    return angle_delta(first, second);
}

/* The shorter turn from one angle to another, from -pi to pi in radians; used for the swinging and the curves of the
 * monkey cars. */
f32 saruCar_angleDifference(f32 first, f32 second) {
    return angle_delta(first, second);
}

/* The shorter turn from the first angle to the second, from -pi to pi in radians; used to turn the view after the
 * player. */
f32 stationCamera_angleDifference(f32 first, f32 second) {
    return angle_delta(first, second);
}
