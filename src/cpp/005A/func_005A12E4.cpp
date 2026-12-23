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
extern f32 D_00635484;
extern const State D_0070F6D8, D_0070F6E0, D_0070F6E8;
extern const char D_0070F6F0[];
void func_00344798(Actor *);
s32 func_00343800(Actor *);
void func_0033E304(Actor *);
s32 func_0032392C(Owner *);
void func_00323A38(Owner *, s32);
void func_003488F8(void *);
f32 func_003317FC(f32);
void func_003452F8(Actor *, s128, f32 (*)(f32), f32, f32);
s32 func_001651E4(Handle *);
void func_003482C0(void *, Handle *, s32, const char *, f32);
s32 func_00351218(Action *);

/* Enters the water: sets the timers, then picks the dive, jump or surface state. */
s32 func_005A12E4(Action *self)
{
    Actor *actor = self->actor;
    func_00344798(actor);
    actor->locked = 1;
    if (func_00343800(actor))
        func_0033E304(actor);
    f32 zero = 0.0f;
    actor->blend = zero;
    Owner *owner = self->owner;
    owner->saved = func_0032392C(owner);
    func_00323A38(self->owner, 11);
    actor->active = 0;
    self->surfaceDelay = (s32)(D_00635484 * 16.499998f * 0.016666666f);
    self->diveDelay = (s32)(D_00635484 * 15.499998f * 0.016666666f);
    if (self->diving) {
        __builtin_memcpy(&self->next, &D_0070F6D8, sizeof(State));
    } else if (self->jumping) {
        func_003488F8(self->actor->sound);
        actor->kind = 9;
        actor->delay = (s32)(D_00635484 * 20.499998f * 0.016666666f);
        __builtin_memcpy(&self->next, &D_0070F6E0, sizeof(State));
    } else {
        f32 y = actor->surface - 6.0f;
        actor->y1 = actor->y2 = actor->y = y;
        actor->dx = actor->dy = zero;
        actor->height1 = actor->height2 = actor->height = -60.0f;
        actor->speedX = actor->speedY = zero;
        self->still = false;
        self->turning = false;
        func_003452F8(actor, actor->facing, func_003317FC, 3.0f, 0.2f);
        func_003488F8(self->actor->sound);
        actor->kind = 6;
        self->clip = CLIP_NONE;
        actor->delay = (s32)(D_00635484 * 20.499998f * 0.016666666f);
        __builtin_memcpy(&self->next, &D_0070F6E8, sizeof(State));
    }
    if (!func_001651E4(&self->bubbles))
        func_003482C0(self->actor->sound, &self->bubbles, 5, D_0070F6F0, 1.0f);
    return func_00351218(self);
}
}
