#include "common.h"
#include "m2c_macros.h"
s32 func_00350988(void *);
f32 func_00345160(void *);
extern f32 *D_00697CF4;

f32 func_005A63B8(void *arg0)
{
    s32 idx = 1;
    s32 mode = func_00350988(arg0);
    if (mode == 3) {
        idx = 3;
    } else if (mode == 6) {
        s32 hi = 0.98f <= func_00345160(M2C_FIELD(arg0, void **, 0x20)) ? 2 : 0;
        /* matching device: preserve the neighboring load and store order. */
        __asm__ volatile("" ::: "memory");
        idx = hi ? 5 : idx;
    }
    return D_00697CF4[idx];
}
