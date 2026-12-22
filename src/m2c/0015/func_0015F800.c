#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015F49C();             /* extern */
M2C_UNK func_0016EE20();                  /* extern */
M2C_UNK **func_0041B800();                   /* extern */
M2C_UNK *func_0044E420();                    /* extern */
extern M2C_UNK **D_0063D588;

void func_0015F800(M2C_UNK **arg0) {
    u8 scratch[16];
    M2C_UNK **var_s1;
    M2C_UNK **temp_v0;
    M2C_UNK **temp_v0_3;
    M2C_UNK **var_s0;
    M2C_UNK *temp_v0_2;

    var_s1 = arg0;
    temp_v0 = func_0041B800(0xC);
    var_s0 = temp_v0;
    func_0016EE20(temp_v0);
    func_0016EE20(var_s0 + 1);
    temp_v0_2 = func_0044E420(0xC);
    *var_s1 = var_s0;
    M2C_FIELD(var_s0, M2C_UNK **, 8) = temp_v0_2;
    M2C_FIELD(temp_v0_2, M2C_UNK **, 0) = temp_v0_2;
    M2C_FIELD(temp_v0_2, M2C_UNK **, 4) = temp_v0_2;
    temp_v0_3 = func_0041B800(0x100);
    var_s0 = temp_v0_3;
    func_0015F49C(temp_v0_3, 0);
    D_0063D588 = var_s0;
    return;
}
