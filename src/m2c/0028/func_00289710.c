#include "common.h"
#include "m2c_macros.h"

s32 func_00289414(f32);                             /* extern */
extern f32 D_00635488;

s32 func_00289710(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(arg0, s32 *, 4) != 0) {
        var_v0 = func_00289414(M2C_FIELD(arg0, f32 *, 0xC));
        if (var_v0 != 0) {
            M2C_FIELD(arg0, f32 *, 0xC) = (f32) (M2C_FIELD(arg0, f32 *, 0xC) + D_00635488);
        }
    }
    return var_v0;
}
