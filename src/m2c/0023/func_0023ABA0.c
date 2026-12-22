#include "common.h"
#include "m2c_macros.h"

s32 *func_0041B8B0();                            /* extern */

void func_0023ABA0(void *arg0, s32 arg1) {
    s32 *temp_v0;
    s32 var_s0;
    void *var_s1;

    var_s0 = arg1;
    var_s1 = arg0;
    if (M2C_FIELD(arg0, s32 *, 0x10) >= arg1) {
        goto block_2;
    }
    func_0023AB64(arg0);
    temp_v0 = func_0041B8B0(var_s0 * 4);
    M2C_FIELD(var_s1, s32 **, 0x14) = temp_v0;
    M2C_FIELD(var_s1, s32 *, 0x10) = var_s0;
block_2:
    return;
}
