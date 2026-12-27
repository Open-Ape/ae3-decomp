/* matching device: -fno-strict-aliasing keeps initialization stores ordered */
#include "common.h"
#include "game/enemies/enemy_MonkeyRobot.h"
s32 enemy_ActionMachine_dispatch(void *, int);
void Puppet_playClip(void *, s32, u32, s32);
extern f32 game_pictureTime;
extern s32 enemy_MonkeyRobot_ImpulseTimerContinuation_vtable;
extern s32 enemy_MonkeyRobot_ImpulseAnimContinuation_vtable;
extern s32 D_007344E0;
extern s32 D_00734720;
extern s8 D_00734968;
extern s8 D_00734970;
extern s32 *D_00734978;
extern s32 *D_00734980;

/* Starts the impulse animation, rider clip and repeating visibility timer and sets the hit reaction guard. */
s32 enemy_MonkeyRobot_enterImpulse(enemy_MonkeyRobot *self) {
    f32 speed;
    if (D_00734968 == 0) {
        D_00734968 = 1;
        D_00734978 = &enemy_MonkeyRobot_ImpulseAnimContinuation_vtable;
    }
    if (D_00734970 == 0) {
        D_00734970 = 1;
        D_00734980 = &enemy_MonkeyRobot_ImpulseTimerContinuation_vtable;
    }
    speed = game_pictureTime;
    self->unknown_6F4 = speed;
    self->unknown_6F0 = speed;
    self->flag7C2 = 1;
    self->port6FC_value = &D_00734980;
    self->unknown_6F8 = 0x1E;
    enemy_ActionMachine_dispatch(&self->part708, 3);
    self->state_timer = 0;
    self->state_flag = 0;
    self->state = &D_007344E0;
    self->state_active = 0;
    self->handler = &D_00734978;
    enemy_ActionMachine_dispatch(&self->steps, 3);
    Puppet_playClip(self->unknown_AE8, (s32)&D_00734720, 0, 0);
    self->unknown_7B8 = 0xA;
    return 0;
}
