#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_005094B4();              /* extern */

void func_00508DE4(void *arg0) {
    u8 sp[0x10];
    s32 var_s1;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = 0x22;
    do {
        func_005094B4(var_s0, sp);
        var_s1 -= 1;
        M2C_FIELD(var_s0, s32 *, 0xC) = 0;
        M2C_FIELD(var_s0, s32 *, 0x14) = 0xD;
        M2C_FIELD(var_s0, s32 *, 0x18) = 0;
        M2C_FIELD(var_s0, s32 *, 0x1C) = 0;
        var_s0 += 0x20;
    } while (var_s1 != -1);
    M2C_FIELD(arg0, s32 *, 0x460) = var_s1;
}
