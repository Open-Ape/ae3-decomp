#include "common.h"
#include "m2c_macros.h"

u8 *func_0036EDAC();       /* extern */
M2C_UNK func_0036EDE8();                        /* extern */
extern M2C_UNK D_006EBEE0;
extern M2C_UNK D_006EBF08;

void func_0050F730(s32 *arg0, s32 arg1) {
    s32 *var_s0;
    s32 var_s1;
    u8 *temp_t7;
    u8 *temp_v0;

    var_s0 = arg0;
    var_s1 = arg1;
    if (M2C_FIELD(arg0, s32 *, 4) >= arg1) {
        goto block_4;
    }
    temp_t7 = M2C_FIELD(arg0, u8 **, 8);
    if (temp_t7 == NULL) {
        goto block_3;
    }
    func_0036EDE8(temp_t7);
block_3:
    temp_v0 = func_0036EDAC(var_s1 << 5, &D_006EBF08, &D_006EBEE0);
    M2C_FIELD(var_s0, u8 **, 8) = temp_v0;
    M2C_FIELD(var_s0, s32 *, 4) = var_s1;
block_4:
    return;
}
