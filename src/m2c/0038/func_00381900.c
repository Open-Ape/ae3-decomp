#include "common.h"
#include "m2c_macros.h"

extern s128 D_0071AD80;

s32 func_00381900(s32 arg0, s32 arg1) {
    s32 var_v0;
    void **temp_v0;

    temp_v0 = func_0038187C(arg0);
    if (temp_v0 != NULL) {
        var_v0 = M2C_FIELD(*temp_v0, s32 (**)(void **, s128, s32), 0xC)(temp_v0, D_0071AD80, arg1) & 0xFF;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
