#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

extern s128 D_007175C0;
extern s128 D_007175D0;
extern s128 D_007175E0;

s32 ControllerEntity_query(s32 arg0, s128 arg1) {
    s32 var_v0;

    var_v0 = arg0 + 0x58;
    if (m2c_ee_eq128(arg1, D_007175C0) == 0) {
        var_v0 = arg0 + 0xF4;
        if (m2c_ee_eq128(arg1, D_007175D0) == 0) {
            var_v0 = (m2c_ee_ne128(arg1, D_007175E0) == 0) ? (arg0 + 0x100) : 0;
        }
    }
    return var_v0;
}
