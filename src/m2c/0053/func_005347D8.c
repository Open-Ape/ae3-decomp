#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0025D738();             /* extern */
s32 func_0025DEE4();                 /* extern */
M2C_UNK func_0025DF0C();             /* extern */
M2C_UNK func_00275C90();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */

/* The Japanese version has this code inside func_00534188 and no separate function. */
#ifndef VERSION_SCPS_15096
void func_005347D8(M2C_UNK *arg0) {
    M2C_UNK **var_s0;
    M2C_UNK **var_s2;
    M2C_UNK *var_s1;
    s32 temp_t7;

    var_s1 = arg0;
    var_s2 = (M2C_UNK **)((u8 *)arg0 + 0x78);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x18C);
    if (temp_t7 < 0) {
        goto block_6;
    }
    if (func_0025DEE4(var_s2, temp_t7) == 0) {
        goto block_5;
    }
    var_s0 = M2C_FIELD(var_s1, M2C_UNK ***, 0x190);
    if (var_s0 == NULL) {
        goto block_4;
    }
    func_00275C90(var_s0);
    func_0041A3B0(var_s0);
block_4:
    M2C_FIELD(var_s1, M2C_UNK ***, 0x190) = NULL;
    func_0025DF0C(var_s2, M2C_FIELD(var_s1, s32 *, 0x18C));
block_5:
    func_0025D738(var_s2, M2C_FIELD(var_s1, s32 *, 0x18C));
    M2C_FIELD(var_s1, s32 *, 0x18C) = -1;
    M2C_FIELD(var_s1, s32 *, 0x188) = -1;
block_6:
    return;
}
#endif
