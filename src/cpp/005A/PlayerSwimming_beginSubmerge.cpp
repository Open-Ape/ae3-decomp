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
void EffectHandle_stop(Handle *, s32);
Node *MotionPlayer_queueMotion(void *, Name *, s32, f32);
void *PlayerBody_getMotionPlayer(Actor *);
void PlayerBody_startSlide(Actor *, f32);
void playerMotion_makeWhole(Name *, const char *);
s32 PlayerState_updateAll(Action *);
extern const f32 game_pictureRate;
extern const State PlayerSwimming_Step_Submerge;
extern const char D_0070F790[];

/* Step in which the dive begins after its button was held for 0.1 seconds: a small leap upwards with the dive motion;
 * ripple and jets stop. */
s32 PlayerSwimming_beginSubmerge(Action *self)
{
    Name name;
    Actor *actor = self->actor;
    actor->mode = 8;
    PlayerBody_startSlide(actor, -156.0f);
    actor->fall.step = 0.0f;
    actor->fall.rate = 0.0f;
    actor->fall.previous = actor->fall.next = actor->fall.current = 30.0f;
    playerMotion_makeWhole(&name, D_0070F790);
    Node *node = MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(actor), &name, 20, 0.9f);
    self->turning = false;
    self->phase = 4;
    node->part->enabled = 1;
    self->timer = (s32)(game_pictureRate * 20.499998f * 0.016666666f);
    EffectHandle_stop(&self->effect, 1);
    for (s32 i = 0; i < 2; i++)
        EffectHandle_stop(&self->trails[i], 1);
    const State *state = &PlayerSwimming_Step_Submerge;
    s32 handler = state->handler, adjustment = state->adjustment;
    self->next.handler = handler;
    self->next.adjustment = adjustment;
    return PlayerState_updateAll(self);
}
}
