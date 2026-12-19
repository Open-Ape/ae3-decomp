/* matching device: -O2 -G0 for this instruction order. */
#include "common.h"

/* Field names are inferred from the three intervals of the curve. */
typedef struct Curve_00185DBC {
    f32 total;
    f32 speed;
    f32 accel;
    f32 t1;
    f32 t2;
} Curve_00185DBC;

f32 func_00185DBC(Curve_00185DBC *c, f32 t)
{
    /* matching device: keep the end time in f5 until the deceleration calculation. */
    register f32 end asm("$f5");
    /* matching device: hold the two distances in f7 and f3 through the last product. */
    register f32 half asm("$f7");
    register f32 dist asm("$f3");
    f32 v;
    f32 h;
    f32 a;
    f32 b;

    if (t <= 0.0f) {
        return 0.0f;
    }
    a = c->t1;
    b = c->t2;
    end = a + b;
    if (end < t) {
        return c->total;
    }
    v = c->speed;
    h = 0.5f;
    f32 p = v * a;
    half = p * h;
    if (t < a) {
        /* matching device: keep the unscaled product live across the first interval test. */
        asm("" :: "f"(p));
        return c->accel * (t * t) * h;
    }
    /* matching device: preserve the six values across the middle interval test. */
    asm volatile("" :: "f"(a), "f"(b), "f"(v), "f"(half), "f"(end), "f"(h) : "$f3");
    if (t < b) {
        return half + v * (t - a);
    }
    t = end - t;
    dist = half + v * (b - a);
    /* matching device: keep the first distance live when rounding the second. */
    asm("" : "+f"(dist) : "f"(half));
    /* matching device: use f0 for the deceleration term. */
    register f32 tail asm("$f0") = c->accel * (t * t) * h;
    return dist + (half - tail);
}
