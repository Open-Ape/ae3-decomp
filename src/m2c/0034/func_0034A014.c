#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

s32 func_0037D348(void);                                /* extern */
extern s128 D_007121E0;
extern s128 D_007121F0;
extern s128 D_00712200;
extern s128 D_00712210;
extern s128 D_00712220;
extern s128 D_00712230;
extern s128 D_00712240;
extern s128 D_00712250;
extern s128 D_00712260;
extern s128 D_00712270;

void *func_0034A014(void *arg0, s128 arg1) {
    void *var_v0;

    if (m2c_ee_eq128(arg1, D_007121E0) != 0) {
        var_v0 = M2C_FIELD(arg0, void **, 0x5C);
    } else if (m2c_ee_eq128(arg1, D_007121F0) != 0) {
        var_v0 = M2C_FIELD(arg0, void **, 0x60);
    } else {
        var_v0 = arg0 + 0x64;
        if ((m2c_ee_eq128(arg1, D_00712200) == 0) && (var_v0 = arg0 + 0x180, (m2c_ee_eq128(arg1, D_00712210) == 0))) {
            if (func_0037D348() != 0) {
                var_v0 = arg0 + 0x70;
                if ((m2c_ee_eq128(arg1, D_00712220) == 0) && (var_v0 = arg0 + 0x110, (m2c_ee_eq128(arg1, D_00712230) == 0)) && (var_v0 = arg0 + 0x188, (m2c_ee_eq128(arg1, D_00712240) == 0)) && (var_v0 = arg0 + 0x1A0, (m2c_ee_eq128(arg1, D_00712250) == 0)) && (var_v0 = arg0 + 0x1D0, (m2c_ee_eq128(arg1, D_00712260) == 0))) {
                    var_v0 = arg0 + 0x258;
                    if (m2c_ee_eq128(arg1, D_00712270) == 0) {
                        goto block_15;
                    }
                }
            } else {
block_15:
                var_v0 = NULL;
            }
        }
    }
    return var_v0;
}
