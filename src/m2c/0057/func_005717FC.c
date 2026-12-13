#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

extern s128 D_00707E90;

void *func_005717FC(void *arg0, s128 arg1) {
    void *var_v0;

    var_v0 = arg0 + 0x58;
    if ((M2C_FIELD(arg0, s32 *, 0x60) == 0) || (m2c_ee_eq128(arg1, D_00707E90) == 0)) {
        var_v0 = NULL;
    }
    return var_v0;
}
