#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_00256554();                /* extern */
void *func_00268AA4();                        /* extern */
extern M2C_UNK D_00649D70;

M2C_UNK *func_00277F94(void *arg0, s32 arg1) {
    s32 var_s1;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = arg1;
    if (M2C_FIELD(arg0, u8 *, 0x176) == 0) {
        goto block_2;
    }
    if (func_00275ED4(var_s0, 1) == 0) {
        goto block_4;
    }
block_2:
    return func_00256554(func_00268AA4(M2C_FIELD(var_s0, void **, 0x1C)), var_s1);
block_4:
    return &D_00649D70;
}
