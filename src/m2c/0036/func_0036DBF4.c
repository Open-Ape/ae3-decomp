// func_0036DBF4: fast cosine. Reduces |x| by the nearest multiple of pi/2 and evaluates the sine or cosine
// polynomial for that quadrant.
#include "common.h"

static inline f32 CosPoly(f32 x)
{
    f32 z = x * x;
    return (z * -0.499999702f + 1.0f) + (z * -0.001366096898f + 0.04166105017f) * (z * z);
}

static inline f32 SinPoly(f32 x)
{
    f32 z = x * x;
    return ((z * -0.1666666269f + 1.0f) + (z * -0.000195870758f + 0.008332704194f) * (z * z)) * x;
}

/* matching device: cvt.w.s/cvt.s.w helper keeps the truncation in the FPU (EE GCC always goes through a GPR) */
static inline f32 Trunc(f32 x)
{
    f32 r;
    __asm__ __volatile__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x));
    return r;
}

f32 func_0036DBF4(f32 x)
{
    f32 n;
    s32 q;

    x = __builtin_fabsf(x);
    __asm__ __volatile__(""); /* matching device: barrier ends the scheduling region after abs.s */
    n = Trunc((x + 0.7853981853f) * 0.6366197467f);
    q = (s32)n;
    x = x - n * 1.570796371f;
    switch (q & 3) {
    case 0:
        return CosPoly(x);
    case 1:
        return SinPoly(-x);
    case 2:
        return -CosPoly(x);
    default:
        return SinPoly(x);
    }
}
