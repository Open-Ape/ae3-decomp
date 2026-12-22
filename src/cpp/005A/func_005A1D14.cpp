#include "common.h"

/* Layouts inferred from the shared actor setters. Field names are guesses. */
struct Motion { f32 rate, step; u32 pad; f32 current, previous, next; };
struct Actor {
    u8 pad[0x50];
    Motion height;
    u8 gap[0x240 - 0x68];
    Motion fall;
    u8 gap258[0x344 - 0x258];
    f32 ground;
    u8 gap348[0x840 - 0x348];
    s32 mode;
};
struct State { s32 handler, adjustment; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 gap[0x2C - 0x24];
    void *owner;
    State next;
    u8 gap38[0x40 - 0x38];
    bool still;
    u8 gap41[0x70 - 0x41];
    s32 idle;
};

static inline f32 Clamp(f32 value, f32 limit)
{
    return (value >? -limit) <? limit;
}

extern "C" {
s32 func_003439A0(Actor *, s32);
s32 func_00351218(Action *);
void func_005A1F00(Action *);
void func_005A26D8(Action *, f32);
void func_005A237C(Action *);
s32 func_00339BF0(Actor *, f32);
void func_00330E9C(void *);
s32 func_0033E804(Actor *, s32, f32, f32);
void func_005A3920(Action *);
extern const State D_0070F7F0;

/* Only the state change returns a value: the other paths end without one, which keeps their last calls as jal. */
s32 func_005A1D14(Action *self)
{
    Actor *actor = self->actor;
    actor->mode = func_003439A0(actor, 2) ? 8 : 2;
    f32 floor = actor->ground - 6.0f - 12.0f;
    if (floor < actor->height.current) {
        f32 speed = Clamp(actor->fall.current + -0.6f, 60.0f);
        actor->fall.step = 0.0f;
        actor->fall.rate = 0.0f;
        actor->fall.previous = actor->fall.next = actor->fall.current = speed;
    } else {
        actor->height.previous = actor->height.next = actor->height.current = floor;
        actor->height.step = 0.0f;
        actor->height.rate = 0.0f;
        actor->fall.rate = actor->fall.step = actor->fall.previous = actor->fall.next =
            actor->fall.current = 0.0f;
    }
    func_005A1F00(self);
    bool moving = false;
    if (func_003439A0(actor, 13) || func_003439A0(actor, 2))
        moving = true;
    if (moving)
        self->idle = 0;
    else
        self->idle++;
    if (self->still || self->idle >= 25) {
        const State *state = &D_0070F7F0;
        s32 handler = state->handler, adjustment = state->adjustment;
        self->next.handler = handler;
        self->next.adjustment = adjustment;
        return func_00351218(self);
    }
    func_005A26D8(self, 90.0f);
    func_005A237C(self);
    if (!func_00339BF0(self->actor, 1.0f)) {
        func_00330E9C(self->owner);
        func_0033E804(self->actor, 2, 0.0f, 0.0f);
    } else {
        func_005A3920(self);
    }
}
}
