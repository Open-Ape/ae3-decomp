#include "common.h"

/* Layouts inferred from the interpolation resets and the accesses below. */
struct VectorTrack { f32 time, duration; s32 curve, pad; u128 value, start, end; };
struct ScalarTrack { f32 time, duration; s32 curve; f32 value, start, end; };
struct Track { VectorTrack path; ScalarTrack height; };

struct Actor {
    u8 pad0[0x10];
    Track position;
    u8 pad70[0x200 - 0x70];
    Track velocity;
    u8 pad260[0x84C - 0x260];
    s32 step;
};

struct PrickHop;
typedef s32 (PrickHop::*Handler)();

struct PrickHop {
    u8 pad0[0x20];
    Actor *actor;
    u8 pad24[8];
    Handler next;
    u8 pad34[4];
    ScalarTrack height;
};

struct Name { s128 data[3]; };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };

extern "C" {
Node *func_0031AF8C(void *, Name *, s32, f32);
void *func_00344DA0(Actor *);
s32 func_00350FA8(Name *, const char *);
s32 func_00351218(PrickHop *);
f32 func_0044C3A8(u128);
u128 func_0047DACC(u128, f32);
f32 func_0057F658(f32);
extern const char D_00710950[]; /* "dmg_s_prick" */
extern const Handler D_00710970;
}

static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    /* matching device: single min.s instruction with the time as the first operand. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline void SetVelocity(Actor *actor, u128 v)
{
    u128 flat = func_0047DACC(v, 0.0f);
    actor->velocity.path.value = flat;
    actor->velocity.path.end = flat;
    actor->velocity.path.start = flat;
    actor->velocity.path.time = actor->velocity.path.duration = 0.0f;
    f32 y = func_0044C3A8(v);
    actor->velocity.height.value = y;
    actor->velocity.height.end = y;
    actor->velocity.height.start = y;
    actor->velocity.height.time = actor->velocity.height.duration = 0.0f;
}

static inline void StartHeight(PrickHop *self, f32 from, f32 to, f32 duration, f32 (*curve)(f32))
{
    self->height.time = 0.0f;
    self->height.value = from;
    self->height.start = from;
    self->height.end = to;
    self->height.duration = duration;
    self->height.curve = (s32)curve;
    self->height.time = Min(self->height.time, duration);
}

/* State entry: stop the actor and lift it 65 units over 1.5 seconds. */
extern "C" s32 func_005A9E08(PrickHop *self)
{
    Actor *actor = self->actor;
    actor->step = 11;
    SetVelocity(actor, 0);

    f32 y = actor->position.height.value;
    f32 rise = 65.0f;
    /* matching device: hide the constant so the sum is scheduled after the velocity stores. */
    asm("" : "+f"(rise));
    StartHeight(self, y, y + rise, 1.5f, func_0057F658);

    Name name;
    func_00350FA8(&name, D_00710950);
    func_0031AF8C(func_00344DA0(actor), &name, 0, 1.0f)->part->enabled = 1;
    self->next = D_00710970;
    return func_00351218(self);
}
