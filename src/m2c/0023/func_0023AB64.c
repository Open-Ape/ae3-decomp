#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3D8();                       /* extern */

void func_0023AB64(void *arg0) {
    s32 *temp_t7;
    void *var_s0;

    var_s0 = arg0;
    temp_t7 = M2C_FIELD(arg0, s32 **, 0x14);
    if (temp_t7 == NULL) {
        goto block_2;
    }
    func_0041A3D8(temp_t7);
block_2:
    M2C_FIELD(var_s0, s32 **, 0x14) = NULL;
    M2C_FIELD(var_s0, s32 *, 0x10) = 0;
    return;
}
