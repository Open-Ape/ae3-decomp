#include "common.h"

namespace {
/* Layout inferred from the input checks, the rise speed and the surface test. */
struct Actor {
    u8 pad[0x50];
    f32 dx, dy;
    u8 pad58[4];
    f32 y, y1, y2;
    u8 pad68[0x1D8];
    f32 speedX, speedY;
    u8 pad248[4];
    f32 height, height1, height2;
    u8 pad258[0x344 - 0x258];
    f32 surface;
};
struct State { s32 (*handler)(); s32 adjustment; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 gap[8];
    void *owner;
    State next;
    f32 depth;
    u8 pad3C[2];
    u8 still;
    u8 pad3F[0x15];
    f32 held;
    u8 pad58[0x1C];
    s32 diveDelay, surfaceDelay;
};
struct Tuning { u8 pad[0x60]; f32 turnRate; };
}

extern "C" {
extern f32 game_pictureTime;
extern Tuning *playerSettings;
extern const State D_0070F760, PlayerSwimming_Step_BeginShootNet;
s32 PlayerBody_hasInput(Actor *, s32);
s32 PlayerState_updateAll(Action *);
void PlayerSwimming_move(Action *, f32);
s32 PlayerBody_shouldSwim(Actor *, f32);
void NormalCostume_takeLastGadget(void *);
s32 PlayerJump_create(Actor *, s32, f32, f32);
void PlayerSwimming_updateMotion(Action *);
s32 PlayerSwimming_updateAir(Action *);

/* matching device: the EE minimum in this form is scheduled after the next argument load. */
static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* True when either input is active, once the delay has run out and the depth is enough. */
static inline bool WantsAction(Action *self)
{
    if (self->surfaceDelay > 0 || self->depth < 0.2f)
        return false;
    Actor *actor = self->actor;
    return PlayerBody_hasInput(actor, 5) || PlayerBody_hasInput(actor, 19);
}

/* Holds the actor at the swimming depth once it has floated up to it. */
static inline void FloatAtSurface(Action *self)
{
    Actor *actor = self->actor;
    f32 y = actor->surface - 6.0f;
    if (y - 0.5f <= actor->y && actor->height >= 0.0f) {
        actor->y1 = actor->y2 = actor->y = y;
        actor->dx = actor->dy = 0.0f;
        actor->height1 = actor->height2 = actor->height = 0.0f;
        actor->speedX = actor->speedY = 0.0f;
        self->still = PlayerBody_hasInput(actor, 2) ^ 1;
    } else {
        self->still = 0;
    }
}

/* Inferred: rises towards the surface until the actor leaves the water or an action starts. */
s32 PlayerSwimming_float(Action *self)
{
    Actor *actor = self->actor;
    if (PlayerBody_hasInput(actor, 13)) {
        self->held += game_pictureTime;
        if (self->held >= 0.1f) {
            __builtin_memcpy(&self->next, &D_0070F760, sizeof(State));
            return PlayerState_updateAll(self);
        }
    } else {
        self->held = 0.0f;
    }
    if (WantsAction(self)) {
        __builtin_memcpy(&self->next, &PlayerSwimming_Step_BeginShootNet, sizeof(State));
        return PlayerState_updateAll(self);
    }
    PlayerSwimming_move(self, playerSettings->turnRate);
    /* matching device: clear both speeds as integers so that no register keeps the float zero. */
    *(s32 *)&actor->speedX = *(s32 *)&actor->speedY = 0;
    actor->height1 = actor->height2 = actor->height = Min(actor->height + 6.0f, 24.0f);
    u8 airborne = PlayerBody_shouldSwim(actor, 1.0f) ^ 1;
    if (airborne || (self->diveDelay <= 0 && PlayerBody_hasInput(actor, 8))) {
        NormalCostume_takeLastGadget(self->owner);
        return PlayerJump_create(self->actor, 2, 0.0f, 0.0f);
    }
    PlayerSwimming_updateMotion(self);
    FloatAtSurface(self);
    return PlayerSwimming_updateAir(self);
}
}
