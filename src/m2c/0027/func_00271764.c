#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00517E14(); /* extern */
extern s8 D_0072D478;
extern u8 D_00772670[];
extern s32 D_007726B0;

s32 func_00271764(void) {
    s32 sp0;
    u8 *p;
    if (D_0072D478 == 0) {
        p = D_00772670;
        sp0 = 0;
        M2C_FIELD(p, s32 *, 0x40) = 0;
        func_00517E14(p, p + 0x40, &sp0);
        D_0072D478 = 1;
    }
    return D_007726B0;
}
