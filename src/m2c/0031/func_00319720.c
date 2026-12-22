#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00319344();                 /* extern */
M2C_UNK func_003194B4();                 /* extern */
s32 func_003195E8();                          /* extern */
void *func_003F7018();                              /* extern */

s32 func_00319720(s32 arg0, u32 arg1, s32 arg2) {
    register s32 result __asm__("t7");
    void *p;
    p = func_003F7018(arg0);
    switch (arg1) {
    case 1:
        if (func_003195E8(p) != 0) { result = -1; break; }
        if (M2C_FIELD(p, s32 *, 8) == 2) func_003194B4(p, arg2);
        else func_00319344(p, arg2);
        goto zero;
    case 8:
        result = func_003195E8(p) == 0 ? 0 : -2;
        break;
    case 16:
        M2C_FIELD(p, s32 *, 8) = 3;
        goto zero;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    default:
zero:
        result = 0;
        break;
    }
    return result;
}
