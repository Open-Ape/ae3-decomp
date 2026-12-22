#include "common.h"
#include "m2c_macros.h"

extern f32 D_00635488;

s32 func_005D1E50(void *arg0) {
    f32 temp_f0;
    s32 var_v0;

    var_v0 = 1;
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x48) + D_00635488;
    M2C_FIELD(arg0, f32 *, 0x48) = temp_f0;
    if (!(M2C_FIELD(arg0, f32 *, 0x44) <= temp_f0)) {
        var_v0 = 0;
    }
    return var_v0;
}
