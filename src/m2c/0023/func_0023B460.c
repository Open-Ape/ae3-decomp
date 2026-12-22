#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3D8();                       /* extern */
s32 *func_0041B8B0();                            /* extern */

void func_0023B460(void *arg0, s32 arg1) {
    s32 *temp_t7;
    s32 *temp_v0;
    s32 var_s1;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = arg1;
    if (M2C_FIELD(arg0, s32 *, 0) >= arg1) {
        goto block_4;
    }
    temp_t7 = M2C_FIELD(arg0, s32 **, 4);
    if (temp_t7 == NULL) {
        goto block_3;
    }
    func_0041A3D8(temp_t7);
block_3:
    temp_v0 = func_0041B8B0(var_s1 * 2);
    M2C_FIELD(var_s0, s32 **, 4) = temp_v0;
    M2C_FIELD(var_s0, s32 *, 0) = var_s1;
block_4:
    return;
}
