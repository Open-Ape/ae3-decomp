#include "common.h"
#include "m2c_macros.h"

extern s128 D_0071AD80;

/* Matrix at which the player hangs on the hanger or rope; false if there is no active one. */
s32 PlayerGrip_getPlayerMatrix(s32 arg0, s32 arg1) {
    s32 var_v0;
    void **temp_v0;

    temp_v0 = PlayerGrip_getActiveTarget(arg0);
    if (temp_v0 != NULL) {
        var_v0 = M2C_FIELD(*temp_v0, s32 (**)(void **, s128, s32), 0xC)(temp_v0, D_0071AD80, arg1) & 0xFF;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
