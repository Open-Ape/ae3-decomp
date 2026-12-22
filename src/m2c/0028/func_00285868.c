#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800();                   /* extern */

void func_00285868(M2C_UNK ***arg0, s32 arg1) {
    u8 scratch[16];
    M2C_UNK ***var_s0;
    M2C_UNK **temp_v0;
    s32 var_s1;

    var_s0 = arg0;
    var_s1 = arg1;
    temp_v0 = func_0041B800(0x10);
    *var_s0 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 0xC) = var_s1;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
    M2C_FIELD(temp_v0, s32 *, 8) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = NULL;
    return;
}
