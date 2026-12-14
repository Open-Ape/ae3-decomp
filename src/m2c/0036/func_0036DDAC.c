// func_0036DDAC: fast tangent. Reduces |x| by the nearest multiple of pi/2; odd quadrants use -(x*(x2*a-b) + 1/x),
// even ones the tangent polynomial; restores the sign of x.
#include "common.h"

/* matching device: cvt.w.s/cvt.s.w helper keeps the truncation in the FPU (EE GCC always goes through a GPR) */
static inline f32 Trunc(f32 x)
{
    f32 r;
    __asm__ __volatile__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x));
    return r;
}

f32 func_0036DDAC(f32 x) {
    f32 sign;
    f32 n;
    f32 r;
    u8 odd;

    sign = (x < 0.0f) ? -1.0f : 1.0f;
    __asm__ __volatile__(""); /* matching device: barrier keeps abs.s after the sign select */
    x = __builtin_fabsf(x);
    __asm__ __volatile__(""); /* matching device: barrier ends the scheduling region after abs.s */
    n = Trunc((x + 0.7853981853f) * 0.6366197467f);
    odd = (s32)n & 1;
    x = x - n * 1.570796371f;
    if (odd) {
        r = -((x * x * -0.02421680838f - 0.3329300582f) * x + 1.0f / x);
    } else {
        f32 y = x * x;
        r = ((y * 0.3349616528f + 1.0f) + (y * 0.09215158224f + 0.1180663481f) * (y * y)) * x;
    }
    return r * sign;
}
