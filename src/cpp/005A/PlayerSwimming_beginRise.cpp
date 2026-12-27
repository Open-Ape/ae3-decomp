#include "common.h"

/* Layouts inferred from the shared actor setters. Field names are guesses. */
struct Motion { f32 rate, step; u32 pad; f32 current, previous, next; };
struct Curve {
    f32 time, duration;
    f32 (*shape)(f32);
    u32 pad;
    f32 value, from, to;
};
struct Clip { u8 pad[0x34]; f32 speed; };
struct Player { u8 pad[0x148]; Clip *clip; };
struct Model { u8 pad[8]; Player *player; };
struct Actor {
    u8 pad[0x160];
    Curve tilt;
    u8 gap[0x240 - 0x17C];
    Motion fall;
};
struct State { s32 handler, adjustment; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 gap[0x30 - 0x24];
    State next;
    u8 gap38[0x40 - 0x38];
    bool still;
    u8 gap41[0xB8 - 0x41];
    s32 phase;
};

extern "C" {
f32 easeInOutEarly(f32);
Model *PlayerBody_getMotion(Actor *);
s32 PlayerState_updateAll(Action *);
extern const State PlayerSwimming_Step_Rise;

/* When ascent starts, tilts the player to 50 degrees over 0.83 seconds, or to 30 degrees over 0.1 seconds during a dash. */
s32 PlayerSwimming_beginRise(Action *self)
{
    f32 speed = -12.0f;
    f32 duration = 0.83f;
    f32 angle = -0.8726645f;
    Actor *actor = self->actor;
    if (self->still) {
        speed = 0.0f;
        duration = 0.1f;
        angle = -0.5235987f;
    }

    actor->fall.step = 0.0f;
    actor->fall.rate = 0.0f;
    actor->fall.previous = actor->fall.next = actor->fall.current = speed;

    f32 zero = 0.0f;
    /* matching device: hold the previous tilt in f2 so the clamp keeps f1. */
    register f32 tilt asm("$f2") = actor->tilt.value;
    actor->tilt.from = tilt;
    actor->tilt.duration = duration;
    actor->tilt.shape = easeInOutEarly;
    /* matching device: min.s in place; the memory inputs keep the fall stores ahead of the clamp. */
    __asm__("min.s %0,%1,%0" : "+f"(duration)
            : "f"(zero), "m"(actor->fall.step), "m"(actor->fall.current),
              "m"(actor->fall.previous), "m"(actor->fall.next));
    actor->tilt.time = duration;
    actor->tilt.to = angle;

    PlayerBody_getMotion(actor)->player->clip->speed = 1.0f;
    const State *state = &PlayerSwimming_Step_Rise;
    /* matching device: hold the handler word in t4 across the clip lookup. */
    register s32 handler asm("$12") = state->handler;
    s32 adjustment = state->adjustment;
    self->next.handler = handler;
    self->next.adjustment = adjustment;
    self->phase = 5;
    return PlayerState_updateAll(self);
}
}
