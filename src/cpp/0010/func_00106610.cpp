#include "common.h"

extern s32 D_00630240;
extern "C" s32 func_00105C74(s32, s32, f32);

static inline f32 MinS(f32 a, f32 b)
{
    f32 r;
    /* matching device: Emit min.s in the call delay slot. */
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

extern "C" s32 func_00106610(s32 a, s32 n, f32 t)
{
    /* matching device: Keep the incoming index live until the clamp. */
    __asm__("" : "+r"(a));
    /* matching device: Reuse f0 for the two clamp constants. */
    register f32 z asm("$f0") = 0.0f;
    /* matching device: Clamp the lower bound in place. */
    __asm__("max.s %0,%0,%1" : "+f"(t) : "f"(z));
    f32 one = 1.0f;
    /* matching device: Load the upper bound before the argument moves. */
    __asm__ volatile("" : : "f"(one));
    s32 r = func_00105C74(D_00630240, a, MinS(t, one));
    if (!(r < n)) {
        r = n - 1;
    }
    return r;
}
