#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800();                    /* extern */
M2C_UNK *func_0044E280();                    /* extern */
M2C_UNK *malloc(M2C_UNK);                           /* extern */

void func_00378BE8(M2C_UNK **arg0) {
    u8 scratch[32];
    M2C_UNK **var_s1;
    M2C_UNK *var_s0;
    M2C_UNK *var_v0;

    var_s1 = arg0;
    var_s0 = func_0041B800(0x10);
    var_v0 = malloc(0xC);
    if (var_v0 != NULL) {
        goto block_2;
    }
    var_v0 = func_0044E280(0xC);
block_2:
    *var_s0 = var_v0;
    var_s0[1] = 0;
    var_s0[2] = 0;
    var_s0[3] = 0;
    *var_s1 = var_s0;
    M2C_FIELD(var_v0, M2C_UNK **, 0) = var_v0;
    M2C_FIELD(var_v0, M2C_UNK **, 4) = var_v0;
    return;
}
