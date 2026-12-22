#include "common.h"
#include "m2c_macros.h"

s32 (***func_0020B754(s64))(M2C_UNK);               /* extern */
M2C_UNK **func_0041B800();                   /* extern */
M2C_UNK *func_0044E280();                    /* extern */
M2C_UNK *malloc(M2C_UNK);                           /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* static */

void func_0031C1DC(M2C_UNK **arg0) {
    u8 scratch[16];
    M2C_UNK **var_s1;
    M2C_UNK *var_s0;
    M2C_UNK *var_v0;

    var_s1 = arg0;
    var_s0 = func_0041B800(4);
    var_v0 = malloc(0xC);
    if (var_v0 != NULL) {
        goto block_2;
    }
    var_v0 = func_0044E280(0xC);
block_2:
    *var_s1 = var_s0;
    *var_s0 = var_v0;
    M2C_FIELD(var_v0, M2C_UNK **, 0) = var_v0;
    M2C_FIELD(var_v0, M2C_UNK **, 4) = var_v0;
    return;
}
