#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0042D300();      /* extern */

void func_00228F24(void *arg0, s8 *arg1, s32 arg2) {
    s8 *var_s1;
    void *var_s0;

    M2C_FIELD(arg0, s32 *, 0x28) = arg2;
    var_s0 = arg0;
    var_s1 = arg1;
    func_0042D300(arg0, arg1, 0x10);
    M2C_FIELD(var_s0, s32 *, 0x1C) = (s32) M2C_FIELD(var_s1, s32 *, 0x18);
    M2C_FIELD(var_s0, s32 *, 0x20) = (s32) M2C_FIELD(var_s1, s32 *, 0x1C);
    M2C_FIELD(var_s0, s32 *, 0x10) = (s32) M2C_FIELD(var_s1, s32 *, 0x20);
    M2C_FIELD(var_s0, s32 *, 0x14) = (s32) M2C_FIELD(var_s1, s32 *, 0x24);
    M2C_FIELD(var_s0, s32 *, 0x18) = (s32) M2C_FIELD(var_s1, s32 *, 0x28);
    M2C_FIELD(var_s0, s32 *, 0x24) = (s32) M2C_FIELD(var_s1, s32 *, 0x2C);
}
