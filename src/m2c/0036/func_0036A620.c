#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800();                    /* extern */
M2C_UNK func_005B9010();          /* extern */
M2C_UNK func_005B94D8();                   /* extern */

void func_0036A620(void *arg0) {
    u8 scratch[16];
    M2C_UNK *temp_v0;
    M2C_UNK *var_s0;
    void *var_s1;

    var_s1 = arg0;
    temp_v0 = func_0041B800(0x34);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = NULL;
    var_s0 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
    func_005B94D8((u8 *)temp_v0 + 8);
    func_005B94D8((u8 *)var_s0 + 0x18);
    func_005B9010(var_s0, 0);
    M2C_FIELD(var_s0, s32 *, 0x28) = 0;
    M2C_FIELD(var_s0, s32 *, 0x2C) = 0;
    M2C_FIELD(var_s0, s32 *, 0x30) = 0;
    M2C_FIELD(var_s1, M2C_UNK **, 0) = var_s0;
    M2C_FIELD(var_s1, s32 *, 0x14) = 0;
    M2C_FIELD(var_s1, s32 *, 0x10) = 0;
    M2C_FIELD(var_s1, s32 *, 0xC) = 0;
    M2C_FIELD(var_s1, s32 *, 8) = 0;
    M2C_FIELD(var_s1, s32 *, 4) = 0;
    return;
}
