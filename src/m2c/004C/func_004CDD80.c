#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK func_00415988();                   /* extern */
M2C_UNK func_0042B16C();               /* extern */
M2C_UNK func_00626D78();        /* extern */
extern u32 D_0072BFB0;
extern M2C_UNK D_006DC0E8;

s32 *func_004CDD80(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_s2;
    u32 temp_s0;

    s32 len;
    temp_s0 = (arg4) - arg3;
    len = arg2 - arg1;
    if (temp_s0 >= (u32) D_0072BFB0) {
        func_00415988(&D_006DC0E8);
    }
    temp_s2 = arg1 - *arg0;
    func_00626D78(arg0, temp_s2, len, temp_s0);
    if (temp_s0 != 0) {
        func_0042B16C(*arg0 + temp_s2, arg3, temp_s0);
    }
    return arg0;
}
