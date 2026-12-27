/* matching device: -mvu0-use-vf1-vf31 for the vector arithmetic. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the state reset, the effect call and the message sent to the target. */
struct Handler {
    const void *vt;
};

struct Name {
    u128 lo, hi;
};

struct Message {
    u128 direction;
    u128 point;
    f32 power;
    u128 kind;
    s64 serial;
};

struct Target;
struct Methods {
    u8 pad0[0x18];
    s32 (*send)(Target *, s32, s32, Message *);
};
struct Target {
    Methods *vt;
    u8 pad4[0x30 - 4];
    Vec position;
};

struct Body {
    u8 pad0[0x40];
    u128 position;
};

struct State {
    Handler *table;
    void *item;
    s32 timer;
    bool flag, padD, active;
};

struct Self {
    u8 pad0[4];
    s32 id;
    u8 pad8[0x24 - 8];
    Body *body;
    u8 pad28[0x5D4 - 0x28];
    State state;
    u8 pad5E4[0x5EC - 0x5E4];
    Handler *handler;
    u8 pad5F0[8];
    u8 steps[0x6F0 - 0x5F8];
    s32 mode;
    u8 pad6F4[0xBE8 - 0x6F4];
    bool unkBE8;
};

struct Result {
    s16 index, id;
};

extern "C" {
extern Handler D_00734D80;
extern s8 D_00734FC0;
extern Handler D_00734FC8;
extern const void *enemy_MonkeyUfo_TouchAnimContinuation_vtable;
extern const Name D_006D49C0;
extern u128 D_006D49E0;
extern s64 D_006A2F28;
s32 enemy_ActionMachine_dispatch(void *, s32);
s32 isPlayer(Target *);
Result *effects_playAt(Result *, Name *, u128);
}

/* Sends the player an enemy_bash hit with power 10 and plays the laser effect on contact, requiring mode 3 outside the
 * Japanese version. */
extern "C" void enemy_MonkeyUfo_onTouch(Self *self, s32, Target *target, s32, s32, const u128 *point)
{
    if (isPlayer(target)) {
#ifndef VERSION_SCPS_15096
        if (self->mode != 3)
            return;
#endif
        if (!D_00734FC0) {
            /* matching device: write the guard before its handler. */
            *(volatile s8 *)&D_00734FC0 = 1;
            D_00734FC8.vt = &enemy_MonkeyUfo_TouchAnimContinuation_vtable;
        }
        self->unkBE8 = false;
        self->state.timer = 0;
        self->state.table = &D_00734D80;
        self->state.flag = false;
        self->state.active = false;
        self->handler = &D_00734FC8;
        enemy_ActionMachine_dispatch(self->steps, 3);
        Result result;
        Name name, copy;
        copy = D_006D49C0;
        name = copy;
        effects_playAt(&result, &name, *point);
        Message message;
        Message *out = &message;
        message.direction = 0;
        message.point = 0;
        s64 serial = D_006A2F28++;
        message.kind = D_006D49E0;
        message.power = 10.0f;
        out->serial = serial;
        Vec offset = __builtin_mips5900_vsub(15, target->position, (Vec)self->body->position, target->position);
        message.direction = (u128)offset;
        s32 id = self->id;
        target->vt->send(target, id, 0, &message);
    }
}
