#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00517DE4();                   /* extern */
extern M2C_UNK D_00649730;

void func_0026F928(s32 arg0, s32 arg1) {
    M2C_UNK *var_s0;
    s32 var_s1;

    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) != 0) {
        goto block_3;
    }
    var_s1 = 1;
    var_s0 = &D_00649730;
loop_2:
    var_s1 -= 1;
    func_00517DE4(var_s0);
    var_s0 = (M2C_UNK *)((u8 *)var_s0 + 0xF0);
    if (var_s1 != -1) {
        goto loop_2;
    }
block_3:
    return;
}
