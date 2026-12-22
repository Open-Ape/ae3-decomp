#include "common.h"
#include "m2c_macros.h"

s32 func_001651E4(s32);                             /* extern */
M2C_UNK func_00165220(s32);                         /* extern */

void func_0010D040(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0xD0;
    if (func_001651E4(temp_s0) != 0) {
        func_00165220(temp_s0);
    }
}
