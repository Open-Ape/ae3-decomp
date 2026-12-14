// func_0036DA14: fast sine. Reduces |x| by the nearest multiple of pi/2, evaluates the sine or cosine polynomial for
// that quadrant and restores the sign of x.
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

f32 func_0036DA14(f32 x)
{
    f32 sign;
    f32 n;
    f32 r;
    s32 q;

    sign = (x < 0.0f) ? -1.0f : 1.0f;
    x = __builtin_fabsf(x);
    __asm__ __volatile__(""); /* matching device: barrier ends the scheduling region after abs.s */
    n = Trunc((x + 0.7853981853f) * 0.6366197467f);
    q = (s32)n;
    x = x - n * 1.570796371f;
    switch (q & 3) {
    case 0:
        r = SinPoly(x);
        break;
    case 1:
        return CosPoly(x) * sign;
    case 2:
        r = SinPoly(-x);
        break;
    default:
        r = -CosPoly(x);
        break;
    }
    return r * sign;
}
