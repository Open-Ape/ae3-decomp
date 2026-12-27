#include "common.h"
#include "m2c_macros.h"

void *MotionPlayer_queueMotion(void *, void *, s32, f32);
void **playerCamera_findInterface();
void *PlayerBody_getMotionPlayer(void *);
s32 playerMotion_makeWhole(void *, const void *);
s32 PlayerState_updateAll(void *);
typedef struct { s32 a, b; } Pair;
extern const Pair PlayerClimb_Step_ClimbDown;
extern M2C_UNK D_00711010;

/* Step in which sliding down the bar begins, when the stick is pulled back. */
s32 PlayerClimb_beginClimbDown(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    void **temp_v0;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s1, s32 *, 0x840) = 0x18;
    temp_v0 = playerCamera_findInterface();
    M2C_FIELD(*temp_v0, void (**)(void **, M2C_UNK), 0x1C)(temp_v0, 0);
    playerMotion_makeWhole(sp, &D_00711010);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(temp_s1), sp, 4, 1.0f);
    M2C_FIELD(arg0, s32 *, 0x30) = PlayerClimb_Step_ClimbDown.b;
    M2C_FIELD(arg0, s32 *, 0x40) = 2;
    M2C_FIELD(arg0, s32 *, 0x2C) = PlayerClimb_Step_ClimbDown.a;
    return PlayerState_updateAll(arg0);
}
