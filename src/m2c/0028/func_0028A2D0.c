#include "common.h"
#include "m2c_macros.h"

s32 func_00289EB8(f32);                             /* extern */
extern f32 D_00635488;

s32 func_0028A2D0(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(arg0, s8 *, 0x50) != 0) {
        var_v0 = func_00289EB8(M2C_FIELD(arg0, f32 *, 4));
        if (var_v0 != 0) {
            M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 4) + D_00635488);
        }
    }
    return var_v0;
}
