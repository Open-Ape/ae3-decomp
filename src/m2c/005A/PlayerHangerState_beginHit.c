#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } Pair;

void *MotionPlayer_queueMotion(void *, void *, s32, f32);
void PlayerFace_setMood();
void *PlayerBody_getMotionPlayer(void *);
s32 playerMotion_makeWhole();
s32 PlayerState_updateAll();
extern f32 game_pictureRate;
extern const Pair PlayerHangerState_Step_RecoverFromHit;
extern M2C_UNK D_00710EB0;
extern M2C_UNK D_00710EC0;

/* Step in which a hit on the hanging player begins: hurt motions and the times until he recovers. */
s32 PlayerHangerState_beginHit(void *arg0) {
    u8 sp[0x60] __attribute__((aligned(16)));
    void *temp_s1;
    void *temp_v0;

    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s1, s32 *, 0x840) = 0x1A;
    M2C_FIELD(temp_s1, s32 *, 0x48C) = (s32) (M2C_FIELD(temp_s1, s32 *, 0x48C) | 0x100);
    PlayerFace_setMood(temp_s1 + 0x2E8, 9);
    M2C_FIELD(arg0, _Bool *, 0x3D) = 0;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x34), s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x40) = (s32) (game_pictureRate * 90.49999f * 0.016666666f);
    M2C_FIELD(arg0, s32 *, 0x44) = (s32) (game_pictureRate * 18.499998f * 0.016666666f);
    playerMotion_makeWhole(sp, &D_00710EB0);
    playerMotion_makeWhole((sp + 0x30), &D_00710EC0);
    temp_v0 = MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(temp_s1), sp, 3, 1.0f);
    M2C_FIELD(M2C_FIELD(temp_v0, void **, 0x140), s32 *, 0x40) = 1;
    MotionPlayer_queueMotion(temp_v0, (sp + 0x30), 0, 1.0f);
    M2C_FIELD(arg0, Pair *, 0x2C) = PlayerHangerState_Step_RecoverFromHit;
    return PlayerState_updateAll(arg0);
}
