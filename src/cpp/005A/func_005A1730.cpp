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
struct State { void (*handler)(); s32 adjustment; };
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
extern f32 D_00635488;
extern Tuning *D_00697CF4;
extern const State D_0070F760, D_0070F768;
s32 func_003439A0(Actor *, s32);
s32 func_00351218(Action *);
void func_005A26D8(Action *, f32);
s32 func_00339BF0(Actor *, f32);
void func_00330E9C(void *);
void func_0033E804(Actor *, s32, f32, f32);
void func_005A237C(Action *);
void func_005A3920(Action *);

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
    return func_003439A0(actor, 5) || func_003439A0(actor, 19);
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
        self->still = func_003439A0(actor, 2) ^ 1;
    } else {
        self->still = 0;
    }
}

/* Inferred: rises towards the surface until the actor leaves the water or an action starts. */
void func_005A1730(Action *self)
{
    Actor *actor = self->actor;
    if (func_003439A0(actor, 13)) {
        self->held += D_00635488;
        if (self->held >= 0.1f) {
            __builtin_memcpy(&self->next, &D_0070F760, sizeof(State));
            func_00351218(self);
            return;
        }
    } else {
        self->held = 0.0f;
    }
    if (WantsAction(self)) {
        __builtin_memcpy(&self->next, &D_0070F768, sizeof(State));
        func_00351218(self);
        return;
    }
    func_005A26D8(self, D_00697CF4->turnRate);
    /* matching device: clear both speeds as integers so that no register keeps the float zero. */
    *(s32 *)&actor->speedX = *(s32 *)&actor->speedY = 0;
    actor->height1 = actor->height2 = actor->height = Min(actor->height + 6.0f, 24.0f);
    u8 airborne = func_00339BF0(actor, 1.0f) ^ 1;
    if (airborne || (self->diveDelay <= 0 && func_003439A0(actor, 8))) {
        func_00330E9C(self->owner);
        func_0033E804(self->actor, 2, 0.0f, 0.0f);
        return;
    }
    func_005A237C(self);
    FloatAtSurface(self);
    func_005A3920(self);
}
}
