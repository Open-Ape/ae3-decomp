#include "common.h"

/* Whether an angle in radians lies within a given distance of another one. */
/* matching device: -fno-sched-spec keeps the lower bound in the second branch. */

s32 FortuneReading_isAngleNear(f32 x, f32 y, f32 r)
{
    f32 ty = (f32)(s32)(y * 0.15915494f);
    f32 tx = (f32)(s32)(x * 0.15915494f);
    f32 tau = 6.2831855f;
    ty = y - ty;
    tx = x - tx;

    /* matching device: reuse the two argument registers for the biased values. */
    register f32 by asm("$f13");
    register f32 bx asm("$f12");
    by = ty + tau;
    bx = tx + tau;
    /* matching device: keep both differences and the bias live until both sums are ready. */
    asm volatile("" :: "f"(by), "f"(bx), "f"(tau), "f"(ty), "f"(tx));
    if (bx <= by + r) {
        /* matching device: reuse the upper bound register for the subtraction. */
        register f32 low asm("$f0");
        low = by - r;
        if (low <= bx)
            return 1;
    }
    return 0;
}
