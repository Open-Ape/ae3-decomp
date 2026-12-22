#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK func_00441F40(s32);                         /* extern */

void func_001094B8(s32 *arg0) {
    s32 var_s0;
    s32 var_s1;

    var_s0 = (s32)((u8 *)arg0 + 0x10);
    var_s1 = 7;
    do {
        var_s1 -= 1;
        func_00441F40(var_s0 + 0x40);
        var_s0 += 0x90;
    } while (var_s1 != -1);
    *arg0 = 0;
}
