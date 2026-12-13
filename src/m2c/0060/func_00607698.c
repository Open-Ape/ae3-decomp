#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

extern s128 D_0071BDB0;

s32 func_00607698(void *arg0, s128 arg1) {
    s32 var_v0;

    var_v0 = 0;
    if (m2c_ee_eq128(arg1, D_0071BDB0) != 0) {
        var_v0 = M2C_FIELD(arg0, s32 *, 0xA0);
    }
    return var_v0;
}
