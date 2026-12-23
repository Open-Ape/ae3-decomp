/* matching device: -fno-schedule-insns for instruction scheduling and register allocation. */
#include "common.h"

s32 func_00105A28(void *, s32);
s32 func_00105B30(s32 *, s32);

s32 func_00105820(u8 *p) {
    s32 n = 10;
    {
        s32 a[n];
        s32 i;
        for (i = 0; i < 10; i++) {
            a[i] = func_00105A28(p + 0x20, i);
        }
        return func_00105B30(a, 10);
    }
}
