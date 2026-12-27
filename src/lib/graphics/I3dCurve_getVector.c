#include "common.h"

typedef struct { u128 slope, intercept; } Line;
typedef struct {
    u128 high, low;
    s32 field20;
    Line *lines;
    const f32 *keys;
    s32 field2C;
    u16 count;
} Curve;
s32 I3dCurve_findSegment(const f32 *, s32, f32);

static inline void Interpolate(u128 *out, Line *line, f32 x)
{
    /* matching device: use t6 for the scalar passed to VU0. */
    register u32 tmp asm("t6");
    /* matching device: the graphics helper evaluates slope*x + intercept in fixed VU registers. */
    __asm__ volatile(
        "mfc1 %0,%3\n\t"
        "lqc2 $vf4,0(%2)\n\t"
        "lqc2 $vf5,16(%2)\n\t"
        "qmtc2 %0,$vf6\n\t"
        "vmulax.xyzw ACC,$vf4,$vf6x\n\t"
        "vmaddw.xyzw $vf9,$vf5,$vf0w\n\t"
        "sqc2 $vf9,0(%1)"
        : "=&r"(tmp) : "r"(out), "r"(line), "f"(x) : "memory");
}

void I3dCurve_getVector(Curve *curve, u128 *out, f32 x)
{
    s32 count = curve->count;
    const f32 *keys = curve->keys;
    s32 i;
    if (count == 0 || (i = I3dCurve_findSegment(keys, count, x)) < 0)
        *out = curve->low;
    else if (i >= count - 1)
        *out = curve->high;
    else
        Interpolate(out, curve->lines + i, x);
}
