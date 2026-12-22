#include "common.h"
#include "m2c_macros.h"

void func_001E1F5C(void *, s32);            /* extern */
M2C_UNK *func_001E1FE4();             /* extern */
M2C_UNK memcpy(M2C_UNK *, u32, u32);                /* extern */
extern M2C_UNK D_006DC4A0;

void func_001F04C4(M2C_UNK *arg0, u32 arg1, u32 arg2) {
    M2C_UNK *temp_v0;
    M2C_UNK *var_s0;
    s32 var_s1;
    u32 var_s2;
    u32 var_s3;

    var_s0 = arg0;
    var_s1 = arg2 + 8;
    var_s2 = arg1;
    var_s3 = arg2;
    if (arg1 != 0) {
        goto block_2;
    }
    M2C_FIELD(var_s0, M2C_UNK **, 4) = NULL;
    return;
block_2:
    temp_v0 = func_001E1FE4(var_s1, &D_006DC4A0);
    M2C_FIELD(var_s0, M2C_UNK **, 4) = temp_v0;
    func_001E1F5C(temp_v0, var_s1);
    memcpy(M2C_FIELD(var_s0, M2C_UNK **, 4), var_s2, var_s3);
    return;
}
