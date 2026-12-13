#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

s32 func_0019E878(s32);                             /* extern */
extern s128 D_006CFC30;
extern s128 D_006CFC50;

s32 func_004B3D28(s32 arg0, s128 arg1) {
    s32 var_v0;

    var_v0 = arg0 + 0x68;
    if (m2c_ee_eq128(arg1, D_006CFC50) == 0) {
        var_v0 = arg0 + 0x6C;
        if (m2c_ee_eq128(arg1, D_006CFC30) == 0) {
            return func_0019E878(arg0 + 0xB0);
        }
    }
    return var_v0;
}
