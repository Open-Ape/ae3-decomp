#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

extern s128 D_006D17B0;
extern s128 D_006D17C0;
extern s128 D_006D17D0;

s32 func_001916D0(s32 arg0, s128 arg1) {
    s32 var_v0;

    var_v0 = arg0 + 8;
    if (m2c_ee_eq128(arg1, D_006D17B0) == 0) {
        var_v0 = arg0 + 0x14;
        if (m2c_ee_eq128(arg1, D_006D17C0) == 0) {
            var_v0 = (m2c_ee_ne128(arg1, D_006D17D0) == 0) ? (arg0 + 0x1C) : 0;
        }
    }
    return var_v0;
}
