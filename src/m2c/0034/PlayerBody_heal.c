#include "common.h"
#include "m2c_macros.h"

s32 colorFlash_getWhiteKeys();
M2C_UNK boss_ColorFlash_start(s32, s32, f32, f32);
f32 PlayerStatus_addEnergy(M2C_UNK *, f32);
s32 statusValues_get();
M2C_UNK StatusValues_setEnergy(s32, f32);
extern M2C_UNK playerStatus;

void PlayerBody_heal(void *arg0, f32 fparg0) {
    s32 temp_s0;
    s32 temp_s0_2;

    temp_s0 = statusValues_get();
    StatusValues_setEnergy(temp_s0, PlayerStatus_addEnergy(&playerStatus, fparg0));
    temp_s0_2 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x2E4), void **, 4), s32 *, 8);
    boss_ColorFlash_start(temp_s0_2, colorFlash_getWhiteKeys(), 1.0f, 1.0f);
}
