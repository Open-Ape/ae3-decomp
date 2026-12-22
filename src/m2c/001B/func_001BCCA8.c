#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001BC9E0();                 /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
M2C_UNK func_002BB03C();                    /* extern */
M2C_UNK func_002BB0A8();                         /* extern */
s32 func_002BB0D0();                                /* extern */
M2C_UNK func_0036D498();                      /* extern */
s128 *func_0041B800();                       /* extern */
extern M2C_UNK D_006D6668;

void func_001BCCA8(s128 **arg0, s32 arg1, s32 arg2, s32 arg3) {
    s128 **var_s1;
    s128 *temp_v0;
    s128 *var_s0;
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
    func_0036D498((u8 *) temp_v0 + 0x10);
    M2C_FIELD(var_s0, s32 *, 0x14) = var_s3;
    M2C_FIELD(var_s0, s128 ***, 0) = var_s1;
    *var_s1 = var_s0;
    M2C_FIELD(var_s0, s32 *, 8) = func_002BB0D0();
    var_s0 = *var_s1;
    temp_a0 = M2C_FIELD(var_s0, s32 (****)(M2C_UNK, s32, M2C_UNK *), 0x14);
    M2C_FIELD(var_s0, s32 *, 4) = (**temp_a0)(temp_a0, M2C_FIELD(var_s0, s32 *, 8) * 0x750, &D_006D6668);
    func_001BC9E0(*var_s1, var_s2);
    func_001BC974((s32 *) *var_s1);
    func_002BB0A8(var_s2);
    return;
block_3:
    return;
}
