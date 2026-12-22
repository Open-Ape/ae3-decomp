#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001C5C1C();                  /* extern */
M2C_UNK func_001C5C88();             /* extern */
M2C_UNK func_002BB03C();                    /* extern */
M2C_UNK func_002BB0A8();                         /* extern */
s32 func_002BB0D0();                                /* extern */
M2C_UNK func_0036D498();                  /* extern */
M2C_UNK **func_0041B800();                   /* extern */
extern M2C_UNK D_006D8058;

void func_001C6030(M2C_UNK **arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK **temp_v0;
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;
    s32 (***temp_a0)(M2C_UNK, s32, M2C_UNK *);
    s32 var_s2;
    s32 var_s3;

    *arg0 = NULL;
    var_s1 = arg0;
    var_s2 = arg1;
    var_s3 = arg3;
    if (var_s2 == 0) {
        goto block_3;
    }
    func_002BB03C(var_s2, arg2);
    temp_v0 = func_0041B800(0x18);
    var_s0 = temp_v0;
    func_0036D498((u8 *)temp_v0 + 0x10);
    M2C_FIELD(var_s0, s32 *, 0x14) = var_s3;
    M2C_FIELD(var_s0, M2C_UNK ***, 0) = var_s1;
    *var_s1 = var_s0;
    M2C_FIELD(var_s0, s32 *, 8) = func_002BB0D0();
    var_s0 = *var_s1;
    temp_a0 = M2C_FIELD(var_s0, s32 (****)(M2C_UNK, s32, M2C_UNK *), 0x14);
    M2C_FIELD(var_s0, s32 *, 4) = (**temp_a0)(temp_a0, M2C_FIELD(var_s0, s32 *, 8) * 0x50, &D_006D8058);
    func_001C5C88(*var_s1, var_s2);
    func_001C5C1C(*var_s1);
    func_002BB0A8(var_s2);
    return;
block_3:
    return;
}
