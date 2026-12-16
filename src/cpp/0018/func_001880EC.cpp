#include "common.h"

extern "C" f32 func_001880EC(f32 cur, f32 target, f32 step)
{
    if (cur != target) {
        f32 pi = 3.1415927f;
        f32 diff;
        diff = cur - target;
        /* matching device: materialize pi alongside the subtraction. */
        __asm__ volatile("" : : "f"(pi));
        if (pi < __builtin_fabsf(diff)) {
            if (target < 0.0f) {
                target += 6.2831855f;
            } else {
                target += -6.2831855f;
            }
        }
        if (cur < target) {
            cur = cur + step <? target;
            if (3.1415927f < cur) {
                cur -= 6.2831855f;
            }
        } else {
            cur = cur - step >? target;
            if (cur < -3.1415927f) {
                cur += 6.2831855f;
            }
        }
    }
    return cur;
}
