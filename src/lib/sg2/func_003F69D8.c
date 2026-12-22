#include "common.h"

extern s32 D_00746EF0[48];
s32 D_0072C60C;

s32 func_004028A0(s32);

void func_003F69D8(void) {
    s32 *p = D_00746EF0;
    s32 i;

    for (i = 47; i >= 0; i--) {
        *p++ = 0;
    }
    func_004028A0(0);
    D_0072C60C = 1;
}
