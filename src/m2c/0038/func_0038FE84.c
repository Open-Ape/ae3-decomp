#include "common.h"
#include "m2c_macros.h"

extern s32 D_00635480;
extern f32 D_00635484;

f32 func_0038FE84(void) {
    f32 var_f1;

    var_f1 = 59.94f / D_00635484;
    if (D_00635480 == 1) {
        var_f1 *= 0.96f;
    }
    return var_f1;
}
