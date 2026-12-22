#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038BE04();                   /* extern */
M2C_UNK func_0038BE18();                   /* extern */
extern M2C_UNK D_00692560;
extern s32 D_00692590;
extern s32 D_00692598;
extern s32 D_006925A0;

void func_0029D844(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = arg1 ^ 0xFFFF;
    if ((temp_s0 | (arg0 ^ 1)) == 0) {
        func_0038BE04(&D_00692560);
        D_00692590 = 0;
        D_00692598 = 0;
        D_006925A0 = 0;
    }
    if ((temp_s0 | arg0) == 0) {
        func_0038BE18(&D_00692560);
    }
}
