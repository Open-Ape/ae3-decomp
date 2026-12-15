#include "common.h"

extern f32 D_0063D55C;

/* matching device: cvt.w.s/cvt.s.w helper keeps the truncation in the FPU (EE GCC always goes through a GPR) */
static inline f32 Trunc(f32 x)
{
    f32 r;
    __asm__ __volatile__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x));
    return r;
}

f32 func_0016436C(u8 *o, f32 x)
{
    f32 m = *(f32 *)(*(u8 **)(o + 0x11C) + 0xD4);

    if (m <= 0.0f) {
        return x;
    }
    {
        f32 p = m * D_0063D55C;
        return x - (x - Trunc(x / p) * p);
    }
}
