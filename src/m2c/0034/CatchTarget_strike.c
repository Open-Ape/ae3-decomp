#include "common.h"
#include "m2c_macros.h"

s32 AimTarget_getEntity();

/* Notifies the target of a catch attempt during a strike or at the start of a direct catch. */
void CatchTarget_strike(void *arg0, s32 arg1) {
    s32 var_s1;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = arg1 & 0xFF;
    if (M2C_FIELD(arg0, s32 *, 0x74) != 0) {
        if (AimTarget_getEntity(arg0) != 0) {
            M2C_FIELD(M2C_FIELD(var_s0, void **, 0), void (**)(void *, s32), 0x1C)(var_s0, var_s1);
        }
    }
}
