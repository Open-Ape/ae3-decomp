#include "common.h"
#include "m2c_macros.h"
void *MotionPlayer_queueMotion(void *, void *, M2C_UNK, f32);
void *PlayerBody_getMotionPlayer(void *);
s32 PlayerEffects_say();
s32 playerMotion_makeWhole();
s32 PlayerState_updateAll();
extern s32 PlayerHanging_Step_PullUp[];
extern s32 D_00711278;

s32 PlayerHanging_beginPullUp(void *arg0) {
    u8 sp[0x30];
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s0, s32 *, 0x840) = 0x18;
    playerMotion_makeWhole(sp, &D_00711278);
    M2C_FIELD(M2C_FIELD(MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(temp_s0), sp, 2, 1.4f), void **, 0x140), s32 *, 0x40) = 1;
    PlayerEffects_say(temp_s0 + 0x3D0, 5);
    {
        s32 a = PlayerHanging_Step_PullUp[0];
        s32 c = PlayerHanging_Step_PullUp[1];
        M2C_FIELD(arg0, s32 *, 0x2c) = a;
        M2C_FIELD(arg0, s32 *, 0x30) = c;
    }
    return PlayerState_updateAll(arg0);
}
