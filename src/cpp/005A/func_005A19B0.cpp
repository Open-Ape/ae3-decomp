#include "common.h"

/* Layouts inferred from the shared actor setters. Field names are guesses. */
struct Motion { f32 rate, step; u32 pad; f32 current, previous, next; };
struct Name { s128 key[2]; f32 params[4]; };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };
struct Handle { s16 index, serial; };
struct Actor {
    u8 pad[0x240];
    Motion fall;
    u8 gap[0x840 - 0x258];
    s32 mode;
};
struct State { s32 handler, adjustment; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 gap[0x30 - 0x24];
    State next;
    u8 gap38[0x3E - 0x38];
    bool turning;
    u8 gap3F[0x50 - 0x3F];
    s32 timer;
    u8 gap54[0xB8 - 0x54];
    s32 phase;
    Handle effect, unusedC0;
    Handle trails[2];
};

extern "C" {
void func_0016525C(Handle *, s32);
Node *func_0031AF8C(void *, Name *, s32, f32);
void *func_00344DA0(Actor *);
void func_00345520(Actor *, f32);
void func_00350FA8(Name *, const char *);
s32 func_00351218(Action *);
extern const f32 D_00635484;
extern const State D_0070F788;
extern const char D_0070F790[];

s32 func_005A19B0(Action *self)
{
    Name name;
    Actor *actor = self->actor;
    actor->mode = 8;
    func_00345520(actor, -156.0f);
    actor->fall.step = 0.0f;
    actor->fall.rate = 0.0f;
    actor->fall.previous = actor->fall.next = actor->fall.current = 30.0f;
    func_00350FA8(&name, D_0070F790);
    Node *node = func_0031AF8C(func_00344DA0(actor), &name, 20, 0.9f);
    self->turning = false;
    self->phase = 4;
    node->part->enabled = 1;
    self->timer = (s32)(D_00635484 * 20.499998f * 0.016666666f);
    func_0016525C(&self->effect, 1);
    for (s32 i = 0; i < 2; i++)
        func_0016525C(&self->trails[i], 1);
    const State *state = &D_0070F788;
    s32 handler = state->handler, adjustment = state->adjustment;
    self->next.handler = handler;
    self->next.adjustment = adjustment;
    return func_00351218(self);
}
}
