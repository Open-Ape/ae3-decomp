#include "common.h"
#include "m2c_macros.h"

M2C_UNK cameras_add();
void PlayerCamera_construct(void *, void *, s32, s32);
s32 (***playerCamera_findInterface())(M2C_UNK);
M2C_UNK **operator_new();
extern M2C_UNK D_00697030;
extern s128 D_007095D0;

/* Makes the camera that shows the monkey found by the radar, a second PlayerCamera with another target, and adds it
 * switched off to the list. */
M2C_UNK **radarCamera_create(s32 arg0, s32 arg1) {
    M2C_UNK **temp_v0;
    M2C_UNK **var_s0;
    s32 var_s1;
    s32 var_s2;

    var_s1 = arg0;
    var_s2 = arg1;
    temp_v0 = operator_new(0x510);
    var_s0 = temp_v0;
    PlayerCamera_construct(temp_v0, &D_00697030, var_s1, var_s2);
    M2C_FIELD(M2C_FIELD(*var_s0, void *(**)(M2C_UNK **, s128), 0x18)(var_s0, D_007095D0), s32 *, 4) = 2;
    cameras_add(var_s0);
    return var_s0;
}
