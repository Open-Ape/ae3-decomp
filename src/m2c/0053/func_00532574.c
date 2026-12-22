#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0025D4FC();                      /* extern */
M2C_UNK func_004D9A50();                      /* extern */

void func_00532574(void *arg0, s32 arg1, s32 arg2) {
    s32 var_s0;
    s32 var_s1;
    s32 var_t5;
    void *var_s2;
    void *var_t6;

    var_s0 = arg1;
    var_s1 = arg2;
    var_s2 = arg0;
    func_004D9A50(arg0);
    M2C_FIELD(var_s2, s32 *, 0x68) = var_s0;
    M2C_FIELD(var_s2, s32 *, 0x64) = -1;
    M2C_FIELD(var_s2, s32 *, 0x6C) = var_s1;
    M2C_FIELD(var_s2, s32 *, 0x60) = 0;
    M2C_FIELD(var_s2, s32 *, 0x70) = 0;
    func_0025D4FC(var_s2 + 0x78);
    M2C_FIELD(var_s2, s8 *, 0x140) = 0;
    var_t6 = var_s2 + 0x14C;
    var_t5 = 6;
loop_1:
    M2C_FIELD(var_t6, s32 *, 0) = 0;
    var_t5 -= 1;
    M2C_FIELD(var_t6, s32 *, 4) = 0;
    var_t6 += 8;
    if (var_t5 != -1) {
        goto loop_1;
    }
    M2C_FIELD(var_s2, s32 *, 0x188) = var_t5;
    M2C_FIELD(var_s2, s32 *, 0x190) = 0;
    M2C_FIELD(var_s2, s32 *, 0x18C) = var_t5;
    M2C_FIELD(var_s2, s8 *, 0x19D) = 0;
    M2C_FIELD(var_s2, s8 *, 0x19E) = 0;
    M2C_FIELD(var_s2, s8 *, 0x19F) = 0;
    return;
}
