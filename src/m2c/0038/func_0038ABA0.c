#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038AA64();                   /* extern */
extern M2C_UNK D_00699D38;

void func_0038ABA0(s32 arg0, s32 arg1) {
    u8 *var_s0;
    s32 var_s1;

    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) != 0) {
        goto block_3;
    }
    var_s1 = 1;
    var_s0 = (u8 *)&D_00699D38;
loop_2:
    var_s1 -= 1;
    func_0038AA64(var_s0);
    var_s0 += 0x10;
    if (var_s1 != -1) {
        goto loop_2;
    }
block_3:
    return;
}
