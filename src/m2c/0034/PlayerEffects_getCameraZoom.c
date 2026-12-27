#include "common.h"
#include "m2c_macros.h"

void **playerCamera_find();
extern s128 D_007121D0;

/* Returns the camera's field of view tween so the catch sequence can reset it or start a brief zoom. */
s32 PlayerEffects_getCameraZoom(void) {
    s32 (***temp_v0)(M2C_UNK);
    void **temp_v0_2;

    temp_v0_2 = playerCamera_find();
    temp_v0 = M2C_FIELD(*temp_v0_2, s32 (***(**)(void **, s128))(M2C_UNK), 0x18)(temp_v0_2, D_007121D0);
    return (**temp_v0)(temp_v0) + 0x1EC;
}
