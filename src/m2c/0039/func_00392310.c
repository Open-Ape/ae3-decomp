#include "common.h"
#include "m2c_macros.h"

s32 func_001651E4(s32);                             /* extern */
M2C_UNK func_0016525C(s32, M2C_UNK);                /* extern */

void func_00392310(s32 arg0) {
    s32 temp_s0;
    s32 temp_s1;

    temp_s0 = arg0 + 0xB20;
    temp_s1 = arg0 + 0xB24;
    if (func_001651E4(temp_s0) != 0) {
        func_0016525C(temp_s0, 3);
    }
    if (func_001651E4(temp_s1) != 0) {
        func_0016525C(temp_s1, 3);
    }
}
