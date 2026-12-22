#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00267E74(s32);                         /* extern */

void func_005393F4(void *arg0) {
    s32 temp_a0;
    s32 temp_t7;
    s32 var_s2;
    void *var_s0;

    var_s0 = arg0;
    var_s2 = 6;
    do {
        temp_t7 = M2C_FIELD(var_s0, s32 *, 0x30);
        if (temp_t7 != 0) {
            func_00267E74(temp_t7);
            M2C_FIELD(var_s0, s32 *, 0x30) = 0;
        }
        var_s2 -= 1;
        var_s0 += 4;
    } while (var_s2 >= 0);
    temp_a0 = M2C_FIELD(arg0, s32 *, 0x4C);
    if (temp_a0 != 0) {
        func_00267E74(temp_a0);
        M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    }
}
