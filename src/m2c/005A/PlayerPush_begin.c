#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } Pair;

void *MotionPlayer_queueMotion(void *, void *, s32, f32);
void Costume_showWeapon();
void PlayerBody_closeGadgetSelect();
void *PlayerBody_getMotionPlayer(void *);
void PlayerBody_startSlide(void *, f32);
int player_getCharacter();
s32 playerMotion_makeWhole();
s32 PlayerState_updateAll();
extern const Pair PlayerPush_Step_Push;
extern M2C_UNK D_00710F80;

/* Hides the weapon, stops sliding and starts the pushing motion at normal or double speed depending on the character. */
s32 PlayerPush_begin(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    f32 var_f20;
    void *temp_s0;

    var_f20 = 2.0f;
    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s0, s32 *, 0x48C) = 0x1810;
    M2C_FIELD(temp_s0, s32 *, 0x8B8) = 1;
    M2C_FIELD(temp_s0, s32 *, 0x840) = 0x1D;
    PlayerBody_closeGadgetSelect(temp_s0);
    Costume_showWeapon(M2C_FIELD(temp_s0, s32 *, 4), 0);
    PlayerBody_startSlide(temp_s0, 0.0f);
    if (player_getCharacter() != 0) {
        var_f20 = 1.0f;
    }
    playerMotion_makeWhole(sp, &D_00710F80);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(temp_s0), sp, 6, var_f20);
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    M2C_FIELD(arg0, Pair *, 0x2C) = PlayerPush_Step_Push;
    return PlayerState_updateAll(arg0);
}
