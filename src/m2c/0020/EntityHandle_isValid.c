#include "common.h"
#include "m2c_macros.h"

extern s32 D_00647A60;

s32 EntityHandle_isValid(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(arg0, s32 *, 0) != 0) {
        var_v0 = M2C_FIELD(arg0, s32 *, 4) == D_00647A60;
    }
    return var_v0;
}
