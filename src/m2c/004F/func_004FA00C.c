#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00275C90();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */

void func_004FA00C(void *arg0) {
    M2C_UNK **temp_t7;
    M2C_UNK **var_s0;
    void *var_s1;

    var_s1 = arg0;
    var_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0xF8);
    if (var_s0 == NULL) {
        goto block_2;
    }
    func_00275C90(var_s0);
    func_0041A3B0(var_s0);
block_2:
    temp_t7 = M2C_FIELD(var_s1, M2C_UNK ***, 0x94);
    if (temp_t7 == NULL) {
        goto block_4;
    }
    func_0041A3B0(temp_t7);
block_4:
    M2C_FIELD(var_s1, M2C_UNK ***, 0x94) = NULL;
    M2C_FIELD(var_s1, M2C_UNK ***, 0xF8) = NULL;
    return;
}
