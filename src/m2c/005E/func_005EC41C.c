#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015DF6C();                 /* extern */
s32 func_001651E4();                          /* extern */
M2C_UNK func_00165220();                      /* extern */
s32 func_001652A8();                          /* extern */
M2C_UNK func_00256490();            /* extern */
M2C_UNK func_00441F40();                      /* extern */

void func_005EC41C(void *arg0) {
    u8 sp[0x40];
    void *temp_s1;

    temp_s1 = arg0 + 0xB5C;
    if (M2C_FIELD(arg0, u8 *, 0xC0C) != 0) {
        func_00441F40(sp);
        func_00256490(M2C_FIELD(arg0, s32 *, 0xB54), M2C_FIELD(arg0, s32 *, 0xB58), sp);
        func_0015DF6C(func_001652A8(temp_s1), sp);
    } else if (func_001651E4(temp_s1) != 0) {
        func_00165220(temp_s1);
    }
}
