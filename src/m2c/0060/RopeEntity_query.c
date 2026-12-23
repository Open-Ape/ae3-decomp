#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

extern s128 D_0071C3C0;
extern s128 D_0071C3D0;
extern s128 D_0071C3E0;
extern s128 D_0071C3F0;
extern s128 D_0071C400;

s32 RopeEntity_query(s32 arg0, s128 arg1) {
    s32 var_v0;

    var_v0 = arg0 + 0x284;
    if (m2c_ee_eq128(arg1, D_0071C3C0) == 0) {
        var_v0 = arg0 + 0x2F0;
        if (m2c_ee_eq128(arg1, D_0071C3D0) == 0) {
            var_v0 = arg0 + 0x3E0;
            if (m2c_ee_eq128(arg1, D_0071C3E0) == 0) {
                var_v0 = arg0 + 0x4B0;
                if (m2c_ee_eq128(arg1, D_0071C3F0) == 0) {
                    var_v0 = (m2c_ee_ne128(arg1, D_0071C400) == 0) ? (arg0 + 0x4BC) : 0;
                }
            }
        }
    }
    return var_v0;
}
