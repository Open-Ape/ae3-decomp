#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_001EF4CC();       /* extern */
M2C_UNK *func_001EF82C();       /* extern */
M2C_UNK *func_003704E8();      /* extern */
M2C_UNK *func_0041B800();                    /* extern */
extern M2C_UNK *D_00697F10;
extern M2C_UNK D_00714140;

void func_0035CAF8(void *, s32);
void func_0035D2DC(void *, void *, void *, void *);
M2C_UNK *func_00360E50(s32 arg0, M2C_UNK *arg1, u8 *arg2, u8 *arg3) {
    M2C_UNK *temp_v0;
    M2C_UNK *temp_v0_2;
    M2C_UNK *var_s0;
    M2C_UNK *var_s1;
    u8 *var_s2;
    u8 *var_s3;

    var_s1 = arg1;
    var_s2 = arg2;
    var_s3 = arg3;
    temp_v0 = func_0041B800(0x40);
    var_s0 = temp_v0;
    func_0035CAF8(temp_v0, 0);
    temp_v0_2 = func_001EF4CC(func_003704E8(func_001EF82C(func_003704E8(M2C_FIELD(D_00697F10, M2C_UNK **, 0xC)), &D_00714140)), var_s0);
    var_s0 = temp_v0_2;
    func_0035D2DC(func_003704E8(temp_v0_2), var_s1, var_s2, var_s3);
    return var_s0;
}
