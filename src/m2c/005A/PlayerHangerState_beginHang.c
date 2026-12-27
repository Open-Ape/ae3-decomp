#include "common.h"
#include "m2c_macros.h"
void *MotionPlayer_queueMotion(void *, void *, M2C_UNK, f32);
void *PlayerBody_getMotion(void *);
void PlayerFace_setMood(void *, s32);
void PlayerEffects_say(void *, s32);
void PlayerEffects_playGrab(void *, s32);
s32 playerMotion_makeWhole();
s32 PlayerState_updateAll();
extern s32 PlayerHangerState_Step_Hang[];
extern s32 D_00710E50;

/* Step in which quiet hanging begins: motion, face and voice of the player. */
s32 PlayerHangerState_beginHang(void *arg0) {
    u8 sp[0x30];
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s0, s32 *, 0x840) = 0x17;
    M2C_FIELD(temp_s0, s32 *, 0x8B8) = 1;
    {
        void *motion = (u8 *)temp_s0 + 0x3D0;
        /* matching device: preserve the neighboring load and store order. */
        __asm__("" : "+r"(motion));
        PlayerFace_setMood((u8 *)temp_s0 + 0x2E8, 1);
        PlayerEffects_say(motion, 2);
        PlayerEffects_playGrab(motion, 7);
    }
    playerMotion_makeWhole(sp, &D_00710E50);
    MotionPlayer_queueMotion(M2C_FIELD(PlayerBody_getMotion(temp_s0), void **, 8), sp, 2, 1.0f);
    {
        s32 a = PlayerHangerState_Step_Hang[0];
        s32 c = PlayerHangerState_Step_Hang[1];
        M2C_FIELD(arg0, s32 *, 0x2C) = a;
        M2C_FIELD(arg0, s32 *, 0x30) = c;
    }
    return PlayerState_updateAll(arg0);
}
