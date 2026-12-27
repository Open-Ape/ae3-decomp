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
s32 PlayerBody_hasInput(Actor *, s32);
s32 PlayerState_updateAll(Action *);
void PlayerSwimming_checkDash(Action *);
void PlayerSwimming_move(Action *, f32);
void PlayerSwimming_updateMotion(Action *);
s32 PlayerBody_shouldSwim(Actor *, f32);
void NormalCostume_takeLastGadget(void *);
s32 PlayerJump_create(Actor *, s32, f32, f32);
s32 PlayerSwimming_updateAir(Action *);
extern const State D_0070F7F0;

/* Steers toward a depth of 18 units and starts rising on a dash or after 25 frames with neither movement nor dive input. */
s32 PlayerSwimming_swimUnderwater(Action *self)
{
    Actor *actor = self->actor;
    actor->mode = PlayerBody_hasInput(actor, 2) ? 8 : 2;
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
    PlayerSwimming_checkDash(self);
    bool moving = false;
    if (PlayerBody_hasInput(actor, 13) || PlayerBody_hasInput(actor, 2))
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
        return PlayerState_updateAll(self);
    }
    PlayerSwimming_move(self, 90.0f);
    PlayerSwimming_updateMotion(self);
    s32 result;
    if (!PlayerBody_shouldSwim(self->actor, 1.0f)) {
        NormalCostume_takeLastGadget(self->owner);
        result = PlayerJump_create(self->actor, 2, 0.0f, 0.0f);
    } else {
        result = PlayerSwimming_updateAir(self);
    }
    return result;
}
}
