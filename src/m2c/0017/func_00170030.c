#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

extern s128 D_006CE260;
extern s128 D_006CE270;
extern s128 D_006CE280;

s32 func_00170030(s32 arg0, s128 arg1) {
    s32 var_v0;

    var_v0 = arg0 + 8;
    if (m2c_ee_eq128(arg1, D_006CE260) == 0) {
        var_v0 = arg0 + 0x10;
        if (m2c_ee_eq128(arg1, D_006CE270) == 0) {
            var_v0 = (m2c_ee_ne128(arg1, D_006CE280) == 0) ? (arg0 + 0x18) : 0;
        }
    }
    return var_v0;
}
