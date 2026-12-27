#include "common.h"

/* matching device: keep the rounded quotient in a floating-point register. */
static inline f32 rounded(f32 q) {
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(q) : "f"(q));
    return q;
}

#ifdef VERSION_SCPS_15096
extern "C" f32 D_00697004;
/* matching device: the older code has its own abs.s and max.s helpers. */
static inline f32 absolute(f32 v) {
    asm("abs.s %0,%1" : "=f"(v) : "f"(v));
    return v;
}
static inline f32 larger(f32 a, f32 b) {
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
#endif

struct Range {
    f32 lo, hi, rate;
    f32 sign(f32 rate) const { return rate >= 0 ? 1.0f : -1.0f; }
    bool done(f32 x, f32 r) const { return sign(r) > 0 ? x >= hi : x <= lo; }
    f32 end(f32 r) const { return sign(r) > 0 ? hi : lo; }
};

struct Track {
    u8 pad[0x20];
    Range range;
    s32 pad2;
    f32 pos, speed;
    s32 pad3;
    s32 timer, repeats;
};

/* Moves a single motion of the queue on by some seconds; at the end it starts again or stops after the last repetition. */
extern "C" bool MotionPlayer_advanceTrack(u8 *owner, Track *t, f32 delta) {
    f32 &pos = t->pos;
#ifdef VERSION_SCPS_15096
    if (delta != 0)
        pos = larger(pos + delta * t->range.rate * t->speed, 0.0f);
#else
    f32 step = delta * t->range.rate * t->speed;
    if (delta != 0)
        pos = (pos + step) >? 0.0f;
#endif
    if (t->timer > 0 && --t->timer == 0)
        owner[0x153] = 1;
    if (t->speed != 0 && t->range.done(pos, t->range.rate)) {
#ifdef VERSION_SCPS_15096
        if (t->repeats == 0) {
            f32 length = absolute(t->range.hi - t->range.lo);
            pos = pos - (length * t->range.sign(t->range.rate) + D_00697004);
        } else if (--t->repeats <= 0) {
            t->speed = 0;
            t->repeats = 1;
            pos = t->range.end(t->range.rate);
        } else {
            pos = pos - (absolute(t->range.hi - t->range.lo) + D_00697004);
        }
#else
        if (t->repeats && --t->repeats <= 0) {
            t->speed = 0;
            t->repeats = 1;
            pos = t->range.end(t->range.rate);
        } else {
            /* matching device: keep the wrapped position in f2. */
            register f32 x asm("$f2") = pos - t->range.lo;
            asm("" : "+f"(x));
            f32 len = __builtin_fabsf(t->range.hi - t->range.lo);
            pos = (x - rounded(x / len) * len - step) + t->range.lo;
        }
#endif
    }
    return !t->range.done(pos, t->range.rate);
}
