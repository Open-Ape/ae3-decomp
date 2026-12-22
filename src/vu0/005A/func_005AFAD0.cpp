#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));

/* The track layouts are inferred from the interpolation and update calls. */
struct VectorTrack {
    f32 time, duration;
    s32 curve, pad;
    Vec value, start, end;
};

struct ScalarTrack {
    f32 time, duration;
    s32 curve;
    f32 value, start, end;
};

struct Position {
    VectorTrack path;
    ScalarTrack height;
};

struct Blend {
    u8 pad0[0xD8];
    s32 frame;
    u8 padDC[4];
    f32 weight;
};

struct Actor {
    u8 pad0[0x10];
    Position position, offset;
    u8 padD0[0x34C];
    Blend *blend;
    u8 pad420[0x350];
    Vec difference, step;
};

struct Action {
    u8 pad0[0x20];
    Actor *actor;
    u8 pad24[0x10];
    f32 time;
    u8 pad38;
    u8 released;
    u8 pad3A[0x76];
    Vec point, offset;
};

struct Query {
    s32 type;
    f32 value;
    s32 flags;
};

extern "C" {
extern f32 D_00635488;
f32 func_00345160(Actor *);
void func_003451C0(Actor *, f32);
f32 func_0034522C(Actor *);
Action *func_0033E804(Actor *, s32, f32, f32);
Action *func_0033F41C(Actor *, Query *);
f32 func_0044C3A8(Vec);
Vec func_0047DACC(Vec, f32);
}

static inline void ResetOffset(Actor *body, Vec v)
{
    Vec flat = func_0047DACC(v, 0.0f);
    body->offset.path.value = flat;
    body->offset.path.end = flat;
    body->offset.path.start = flat;
    body->offset.path.time = body->offset.path.duration = 0.0f;
    f32 y = func_0044C3A8(v);
    body->offset.height.value = y;
    body->offset.height.end = y;
    body->offset.height.start = y;
    body->offset.height.time = body->offset.height.duration = 0.0f;
}

static inline void FollowPoint(Action *self)
{
    Actor *body = self->actor;
    s128 point = (s128)self->point;
    f32 height = body->position.height.value;
    Vec p = func_0047DACC(body->position.path.value, height);
    /* matching device: keep the owner in s0 and leave s1 to the vectors. */
    register Actor *owner asm("s0") = self->actor;
    body->difference = __builtin_mips5900_vsub(15, (Vec)point, p, p);
    self->point = __builtin_mips5900_vadd(15, self->point, body->step, p);
    ResetOffset(owner, self->offset);
}

static inline void ClearBlend(Actor *body)
{
    if (func_0034522C(body) < 0.5f) {
        Blend *blend = body->blend;
        blend->weight = 0.0f;
        blend->frame = 0;
    }
}

extern "C" Action *func_005AFAD0(Action *self)
{
    Actor *actor = self->actor;
    self->time += D_00635488;
    if (func_00345160(actor) > 0.0f) {
        func_003451C0(actor, 10.471973f);
        if (self->released) {
#ifndef VERSION_SCPS_15096
            ClearBlend(self->actor);
#endif
            return func_0033E804(actor, 2, 1.0f, 30.0f);
        }
    } else if (self->time >= 0.2f) {
        self->released = 1;
    }

    FollowPoint(self);
    Query query;
    query.type = 0x10;
    query.value = -1.0f;
    query.flags = 6;
#ifdef VERSION_SCPS_15096
    return func_0033F41C(actor, &query);
#else
    Action *next = func_0033F41C(actor, &query);
    if (next)
        ClearBlend(self->actor);
    return next;
#endif
}
