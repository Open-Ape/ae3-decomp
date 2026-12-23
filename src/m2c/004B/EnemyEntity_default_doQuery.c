#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

extern s128 D_006CFA50;
extern s128 D_006CFA60;
extern s128 D_006CFA70;

s32 EnemyEntity_default_doQuery(s32 arg0, s128 arg1) {
    s32 var_v0;

    var_v0 = arg0 + 0x68;
    if (m2c_ee_eq128(arg1, D_006CFA50) == 0) {
        var_v0 = arg0 + 0x70;
        if (m2c_ee_eq128(arg1, D_006CFA60) == 0) {
            var_v0 = (m2c_ee_ne128(arg1, D_006CFA70) == 0) ? (arg0 + 0x998) : 0;
        }
    }
    return var_v0;
}
