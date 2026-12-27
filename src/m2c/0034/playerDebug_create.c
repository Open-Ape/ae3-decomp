#include "common.h"
#include "m2c_macros.h"

s128 *operator_new();
M2C_UNK playerDebug_clearShapes();
extern u8 preference_inf_dress;
extern u8 playerDebugEndlessCostume;
extern u8 D_00697232;
extern s8 playerDebugStopClothes;
extern s128 *playerDebug;

void playerDebug_create(void) {
    s128 *temp_v0;
    s128 *var_s0;
    u8 pad[16];

    temp_v0 = operator_new(0x18);
    M2C_FIELD(temp_v0, s32 *, 0) = 0;
    var_s0 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
    M2C_FIELD(temp_v0, s8 *, 8) = 0;
    M2C_FIELD(temp_v0, s32 *, 0xC) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x10) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x14) = 0;
    playerDebug_clearShapes(temp_v0);
    playerDebug = var_s0;
    if (D_00697232 != 0) {
        goto block_2;
    }
    D_00697232 = 1;
    playerDebugEndlessCostume = preference_inf_dress;
block_2:
    playerDebugStopClothes = 0;
    return;
}
