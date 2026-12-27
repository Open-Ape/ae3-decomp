/* matching device: -Os -G0 --param max-pending-list-length=5 keeps the two motion updates in order. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

extern const void *enemy_MonkeyRobot_AngerEndContinuation_vtable;

extern s8 D_00734988;
extern const void *D_007349E8;

/* Field names and the two state layouts are inferred from the reset sequence. */
struct State {
    void *table;
    u8 pad4[4];
    s32 timer;
    s8 flag, pad, active;
    u8 pad13[9];
    const void **handler;
};

struct Motion {
    u8 pad[0x5C];
    s32 mode;
    u8 pad60[4];
    s32 timer;
    s8 flag, on;
    u8 pad6A[0xE];
    s32 count;
    u8 pad7C[8];
    u8 steps[1];
};

struct Owner {
    u8 pad[0x1F8];
    f32 x;
    u8 pad1FC[4];
    f32 y;
    u8 pad204[4];
    f32 angle;
};

struct Sequence;

struct Self {
    u8 pad[0x44];
    Owner *owner;
    u8 pad48[0x440 - 0x48];
    union {
        Motion motion;
        u8 motion_space[0x66C - 0x440];
    };
    State state;
    u8 pad688[8];
    u8 steps[0x7A0 - 0x690];
    v4si target;
    u8 pad7B0[0x50];
    v4si home;
    u8 pad810[0xAF8 - 0x810];
    Sequence *sequence;
};

extern u8 D_00734520[];
extern u8 D_007346E0[];
extern "C" int enemy_ActionMachine_dispatch(void *, int);
extern "C" void enemy_Move_begin(Motion *, f32, f32, f32);
extern "C" void Puppet_playClip(Sequence *, void *, s32, s32);

/* Starts the follow-up anger animations and sends the robot toward home with triple speed and acceleration settings. */
extern "C" void enemy_MonkeyRobot_AngerAnimContinuation_run(void *, void *, Self *self)
{
    if (!D_00734988) {
        D_00734988 = 1;
        D_007349E8 = &enemy_MonkeyRobot_AngerEndContinuation_vtable;
    }
    self->state.timer = 0;
    self->state.flag = 0;
    self->state.active = 0;
    self->state.table = D_00734520;
    self->state.handler = &D_007349E8;
    enemy_ActionMachine_dispatch(self->steps, 3);
    Owner *owner = self->owner;
    f32 x = owner->x * 3.0f;
    f32 y = owner->y * 3.0f;
    f32 a = owner->angle;
    /* matching device: retain the source vector in t6 while loading the angle. */
    register v4si home asm("t6") = self->home;
    /* matching device: copy the home vector in a single aligned store. */
    asm("sq %1,%0" : "=m"(self->target) : "r"(home));
    /* matching device: load the radians scale only after storing the target. */
    asm("" : "+f"(a) : "m"(self->target));
    f32 angle = a * 0.01745329052f;
    self->motion.on = 1;
    self->motion.mode = 2;
    enemy_Move_begin(&self->motion, y, x, angle);
    self->motion.on = 0;
    self->motion.timer = 0;
    self->motion.flag = 0;
    self->motion.count = 0;
    enemy_ActionMachine_dispatch(self->motion.steps, 3);
    Puppet_playClip(self->sequence, D_007346E0, 0, 0);
}
