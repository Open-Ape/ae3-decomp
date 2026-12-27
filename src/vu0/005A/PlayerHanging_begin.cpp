#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* The track layouts are inferred from the interpolation and update calls. */
struct VectorTrack {
    f32 time, duration;
    s32 curve, pad;
    s128 value, start, end;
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

struct Hit {
    Vec point;
    u8 pad10[0x18];
    s32 surface;
    u8 hit;
};

struct Handler {
    s32 code, delta;
};

struct Name {
    s128 text[3];
};

struct Actor {
    u8 pad0[0x10];
    Position position;
    u8 pad70[0x70];
    Vec facing;
    u8 padF0[0x110];
    Position velocity;
    u8 pad260[0x22C];
    s32 flags;
    u8 pad490[0x3B0];
    s32 motion;
    u8 pad844[8];
    s32 field84C;
    u8 pad850[0x68];
    s32 field8B8;
};

struct Action {
    u8 pad0[0x20];
    Actor *actor;
    u8 pad24[8];
    Handler next;
    f32 time;
    u8 supported;
    u8 pad39[3];
    s32 delay;
    u8 pad40[0x60];
    void *surface;
    u8 padA4[0xC];
    Vec point, offset;
};

struct Model {
    u8 pad0[0x2B0];
    u8 field2B0;
};

struct Body {
    u8 pad0[8];
    Model *model;
};

extern "C" {
extern const Handler PlayerHanging_Step_Hang;
extern const char D_00711230[];
void LineHit_construct(Hit *, Vec, Vec, s32, s32, s32);
void *getWallAttribute(s32);
void *MotionPlayer_queueMotion(void *, Name *, s32, f32);
void PlayerBody_hideGadget(Actor *);
Body *PlayerBody_getMotion(Actor *);
void *PlayerBody_getMotionPlayer(Actor *);
s32 playerMotion_makeWhole(Name *, const char *);
s32 PlayerState_updateAll(Action *);
f32 simd_getY(s128);
s128 Vector_withHeight(s128, f32);
}

static inline Vec WithY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: replace Y without unpacking the other three lanes. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

static inline Vec Up()
{
    register Vec unit asm("vf0"); /* matching device: use the VU0 constant for world up. */
    Vec up;
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
}

static inline void MoveBy(Actor *body, Vec v)
{
    Vec p = __builtin_mips5900_vadd(15, (Vec)body->position.path.value, WithY(v, 0.0f), p);
    body->position.path.value = (s128)p;
    s128 flat = Vector_withHeight((s128)p, 0.0f);
    body->position.path.value = flat;
    body->position.path.end = flat;
    body->position.path.start = flat;
    body->position.path.duration = 0.0f;
    body->position.path.time = 0.0f;
    f32 y = body->position.height.value + simd_getY((s128)v);
    body->position.height.value = y;
    body->position.height.end = y;
    body->position.height.start = y;
    body->position.height.duration = 0.0f;
    body->position.height.time = 0.0f;
}

static inline void SetVelocity(Actor *actor, s128 flat)
{
    actor->velocity.path.value = flat;
    actor->velocity.path.end = flat;
    actor->velocity.path.start = flat;
    actor->velocity.path.duration = 0.0f;
    actor->velocity.path.time = 0.0f;
}

static inline void SetClimb(Actor *actor, f32 y)
{
    actor->velocity.height.value = y;
    actor->velocity.height.end = y;
    actor->velocity.height.start = y;
    actor->velocity.height.duration = 0.0f;
    actor->velocity.height.time = 0.0f;
}

extern "C" s32 PlayerHanging_begin(Action *self)
{
    Actor *actor = self->actor;
    actor->flags = 0x5016;
    actor->field84C = 0;
    actor->field8B8 = 1;
    actor->motion = 12;
    SetVelocity(actor, Vector_withHeight(0, 0.0f));
    SetClimb(actor, simd_getY(0));
    self->time = 0.0f;
    self->delay = 2;
#ifndef VERSION_SCPS_15096
    PlayerBody_getMotion(actor)->model->field2B0 = 0;
#endif

    Name name;
    playerMotion_makeWhole(&name, D_00711230);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(actor), &name, 0, 0.6f);

    Vec back = __builtin_mips5900_vmulf(15, actor->facing, 2.5f, back);
    self->offset = WithY(back, 15.0f);
    Vec from = self->point;
    Vec rise = __builtin_mips5900_vmulf(15, Up(), 5.0f, rise);
    from = __builtin_mips5900_vadd(15, from, rise, from);
    /* matching device: keep the lower end in vf2 and leave vf1 to the rise. */
    register Vec to asm("vf2") = __builtin_mips5900_vmulf(15, Up(), -10.0f, to);
    to = __builtin_mips5900_vadd(15, from, to, to);
    Hit result;
    LineHit_construct(&result, from, to, 0, 0, 0);
    if (result.hit)
        self->surface = getWallAttribute(result.surface);
    if (self->supported) {
        PlayerBody_hideGadget(actor);
        Vec step = __builtin_mips5900_vmulf(15, actor->facing, -2.0f, step);
        MoveBy(actor, step);
    }
    __builtin_memcpy(&self->next, &PlayerHanging_Step_Hang, sizeof(Handler));
    return PlayerState_updateAll(self);
}
