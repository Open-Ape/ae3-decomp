#include "common.h"

namespace {
/* Layout inferred from the timers, the depth reset and the effect call. */
struct Actor {
    u8 pad[0x50];
    f32 dx, dy;
    u8 pad58[4];
    f32 y, y1, y2;
    u8 pad68[0x78];
    s128 facing;
    u8 padF0[0x150];
    f32 speedX, speedY;
    u8 pad248[4];
    f32 height, height1, height2;
    u8 pad258[0x344 - 0x258];
    f32 surface;
    u8 pad348[0x88];
    u8 sound[0xB4];
    s32 delay, kind;
    u8 pad48C[0x84C - 0x48C];
    s32 active;
    u8 pad850, locked;
    u8 pad852[0x46];
    f32 blend;
};
struct Owner { u8 pad[0x34]; s32 saved; };
struct State { s32 (*handler)(); s32 adjustment; };
struct Handle { u8 data[4]; };
/* The clip is an enumeration, so its store does not depend on the integer stores around it. */
enum SwimClip { CLIP_NONE };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 gap[8];
    Owner *owner;
    State next;
    u8 pad38[4];
    bool jumping, diving, still, turning;
    u8 pad40[0x34];
    s32 diveDelay, surfaceDelay;
    u8 pad7C[0x3C];
    SwimClip clip;
    u8 padBC[4];
    Handle bubbles;
};
}

extern "C" {
extern f32 game_pictureRate;
extern const State PlayerSwimming_Step_BeginHurt, PlayerSwimming_Step_BeginSwimUnderwater, D_0070F6E8;
extern const char D_0070F6F0[];
void PlayerBody_closeGadgetSelect(Actor *);
s32 PlayerBody_isInAir(Actor *);
void PlayerBody_land(Actor *);
s32 Costume_getCurrentButton(Owner *);
void Costume_selectGadget(Owner *, s32);
void PlayerEffects_playSplash(void *);
f32 easeInOutEarly(f32);
void PlayerBody_startPush(Actor *, s128, f32 (*)(f32), f32, f32);
s32 EffectHandle_isAlive(Handle *);
void PlayerEffects_playAtJoint(void *, Handle *, s32, const char *, f32);
s32 PlayerState_updateAll(Action *);

/* Enters the water: sets the timers, then picks the dive, jump or surface state. */
s32 PlayerSwimming_begin(Action *self)
{
    Actor *actor = self->actor;
    PlayerBody_closeGadgetSelect(actor);
    actor->locked = 1;
    if (PlayerBody_isInAir(actor))
        PlayerBody_land(actor);
    f32 zero = 0.0f;
    actor->blend = zero;
    Owner *owner = self->owner;
    owner->saved = Costume_getCurrentButton(owner);
    Costume_selectGadget(self->owner, 11);
    actor->active = 0;
    self->surfaceDelay = (s32)(game_pictureRate * 16.499998f * 0.016666666f);
    self->diveDelay = (s32)(game_pictureRate * 15.499998f * 0.016666666f);
    if (self->diving) {
        __builtin_memcpy(&self->next, &PlayerSwimming_Step_BeginHurt, sizeof(State));
    } else if (self->jumping) {
        PlayerEffects_playSplash(self->actor->sound);
        actor->kind = 9;
        actor->delay = (s32)(game_pictureRate * 20.499998f * 0.016666666f);
        __builtin_memcpy(&self->next, &PlayerSwimming_Step_BeginSwimUnderwater, sizeof(State));
    } else {
        f32 y = actor->surface - 6.0f;
        actor->y1 = actor->y2 = actor->y = y;
        actor->dx = actor->dy = zero;
        actor->height1 = actor->height2 = actor->height = -60.0f;
        actor->speedX = actor->speedY = zero;
        self->still = false;
        self->turning = false;
        PlayerBody_startPush(actor, actor->facing, easeInOutEarly, 3.0f, 0.2f);
        PlayerEffects_playSplash(self->actor->sound);
        actor->kind = 6;
        self->clip = CLIP_NONE;
        actor->delay = (s32)(game_pictureRate * 20.499998f * 0.016666666f);
        __builtin_memcpy(&self->next, &D_0070F6E8, sizeof(State));
    }
    if (!EffectHandle_isAlive(&self->bubbles))
        PlayerEffects_playAtJoint(self->actor->sound, &self->bubbles, 5, D_0070F6F0, 1.0f);
    return PlayerState_updateAll(self);
}
}
