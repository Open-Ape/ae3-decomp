#include "common.h"
#include "m2c_macros.h"

s32 (***Camera_getActiveRequest(s64))(M2C_UNK);
s128 *playerCamera_getName();
s32 PlayerCameraTarget_get();
M2C_UNK **operator_new();
s32 (***playerCamera_findInterface())(M2C_UNK);

void PlayerCamera_construct(void *, void *, void *, s32);
/* Makes the normal camera behind the player when the player is made. */
M2C_UNK **PlayerCamera_create(void *arg0) {
    M2C_UNK **var_s2;
    s32 var_s0;
    void *var_s1;

    var_s1 = arg0;
    var_s2 = operator_new(0x510);
    var_s0 = PlayerCameraTarget_get(M2C_FIELD(var_s1, s32 *, 0x40));
    PlayerCamera_construct(var_s2, playerCamera_getName(), var_s1, var_s0);
    return var_s2;
}
