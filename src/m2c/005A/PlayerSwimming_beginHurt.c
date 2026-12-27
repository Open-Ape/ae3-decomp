#include "common.h"
#include "m2c_macros.h"
void cameras_shake(f32, f32, f32, f32);
void *MotionPlayer_queueMotion(void *, void *, s32, f32);
void PlayerFace_setMood();
s128 PlayerBody_getHitDirection();
void *PlayerBody_getMotionPlayer();
M2C_UNK PlayerBody_startHitStop();
void PlayerBody_startPush(M2C_UNK *, s128, M2C_UNK *, f32, f32);
M2C_UNK PlayerEffects_say();
void PlayerEffects_playSound();
s32 playerMotion_makeWhole();
s32 PlayerState_updateAll();
extern const f32 game_pictureRate;
typedef struct { s32 first, second; } State;
extern const State PlayerSwimming_Step_Hurt;
extern M2C_UNK D_0070F9F8;
extern M2C_UNK D_0070FA08;
extern M2C_UNK easeOut;

/* Step in which a hit on the swimming player begins: hurt motion, push backwards, short camera shake and voice. */
s32 PlayerSwimming_beginHurt(void *arg0) {
    f32 zero = 0.0f;
    u8 sp[0x30] __attribute__((aligned(16)));
    M2C_UNK *var_s0;
    M2C_UNK *var_s2;
    void *var_s1;

    var_s1 = arg0;
    var_s0 = M2C_FIELD(arg0, M2C_UNK **, 0x20);
    M2C_FIELD(var_s0, s32 *, 0x48C) = 0x1970;
    var_s2 = (void *)var_s0 + 0x3D0;
    {
        /* matching device: keep the store value in t6 until the address is ready. */
        register s32 value asm("t6") = (s32) M2C_FIELD(var_s0, s32 *, 0x840);
        __asm__("" : "+r"(value));
        M2C_FIELD(var_s1, s32 *, 0xB4) = value;
    }
    M2C_FIELD(var_s0, s32 *, 0x840) = 0x1A;
    playerMotion_makeWhole(sp, &D_0070F9F8);
    M2C_FIELD(M2C_FIELD(MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(var_s0), sp, 0, 1.0f), void **, 0x140), s32 *, 0x40) = 1;
    PlayerFace_setMood((void *)var_s0 + 0x2E8, 9);
    PlayerBody_startHitStop(var_s0, 5);
    M2C_FIELD(var_s0, f32 *, 0x24C) = zero;
    M2C_FIELD(var_s0, f32 *, 0x254) = zero;
    M2C_FIELD(var_s0, f32 *, 0x250) = zero;
    M2C_FIELD(var_s0, f32 *, 0x244) = zero;
    M2C_FIELD(var_s0, f32 *, 0x240) = zero;
    PlayerBody_startPush(var_s0, PlayerBody_getHitDirection(var_s0), &easeOut, -15.0f, 0.5f);
    cameras_shake(0.2f, 2.0f, 0.3f, 0.0f);
    M2C_FIELD(var_s1, f32 *, 0x58) = 3.0f;
    M2C_FIELD(var_s1, s32 *, 0x50) = (s32) (game_pictureRate * 48.499996f * 0.016666666f);
    PlayerEffects_say(var_s2, 0x18);
    PlayerEffects_playSound(var_s2, &D_0070FA08);
    M2C_FIELD(var_s1, State *, 0x30) = PlayerSwimming_Step_Hurt;
    return PlayerState_updateAll(var_s1);
}
