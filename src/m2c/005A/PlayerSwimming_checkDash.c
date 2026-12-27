#include "common.h"
#include "m2c_macros.h"
void *MotionPlayer_queueMotion(void *, void *, s32, f32);
s32 PlayerBody_hasInput();
void *PlayerBody_getMotionPlayer(void *);
void PlayerEffects_playSound();
s32 playerMotion_makeWhole();
extern s32 D_0070F790;
extern s32 D_0070F810;

/* Once the input delay expires, pressing jump underwater starts a faster ascent and returns true for that frame only. */
s32 PlayerSwimming_checkDash(void *arg0)
{
    u8 sp[0x30];
    s32 var_v0;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    if (M2C_FIELD(arg0, u8 *, 0x40) == 0) {
        var_v0 = 0;
        if (M2C_FIELD(arg0, s32 *, 0x74) <= 0) {
            if (PlayerBody_hasInput(temp_s0, 8) != 0) {
                M2C_FIELD(arg0, u8 *, 0x40) = 1U;
                PlayerEffects_playSound(temp_s0 + 0x3D0, &D_0070F810);
                playerMotion_makeWhole(sp, &D_0070F790);
                M2C_FIELD(M2C_FIELD(MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(temp_s0), sp, 0xC, 1.0f), void **, 0x140),
                          s32 *, 0x40) = 1;
                var_v0 = 1;
                M2C_FIELD(arg0, s32 *, 0xB8) = 5;
            } else {
                goto block_5;
            }
        }
    } else {
    block_5:
        var_v0 = 0;
    }
    return var_v0;
}
