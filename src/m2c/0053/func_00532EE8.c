#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_0041A3D8();                   /* extern */
M2C_UNK func_00535508();                      /* extern */

void func_00532EE8(M2C_UNK **arg0) {
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;
    M2C_UNK *temp_t7;

    var_s1 = arg0;
    if (M2C_FIELD(arg0, u8 *, 0) == 0) {
        goto block_6;
    }
    func_00535508(arg0);
    var_s0 = M2C_FIELD(var_s1, M2C_UNK ***, 0x40);
    if (var_s0 == NULL) {
        goto block_5;
    }
    temp_t7 = *var_s0;
    if (temp_t7 == NULL) {
        goto block_4;
    }
    func_0041A3D8(temp_t7);
block_4:
    func_0041A3B0(var_s0);
block_5:
    M2C_FIELD(var_s1, M2C_UNK ***, 0x40) = NULL;
    M2C_FIELD(var_s1, u8 *, 0) = 0U;
block_6:
    return;
}
