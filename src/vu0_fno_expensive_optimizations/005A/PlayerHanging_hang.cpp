#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic; -fno-expensive-optimizations keeps
   the order of the wall probe constants. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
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

struct Actor {
    u8 pad0[0x10];
    Position position, offset;
    u8 padD0[0x10];
    Vec facing;
    u8 padF0[0x2E0];
    u8 voice[0x3A0];
    Vec difference, step;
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
    u8 pad40[0x70];
    Vec point, offset;
};

extern "C" {
extern f32 game_pictureTime;
extern const Handler PlayerHanging_Step_BeginPullUp;
extern const char D_00711248[];
void LineHit_construct(Hit *, Vec, Vec, s32, s32, s32);
void LineHit_constructThick(Hit *, Vec, Vec, s32, s32, s32, f32);
s32 PlayerFall_create(Actor *, u8, f32, f32);
s32 PlayerBody_hasInput(Actor *, s32);
Vec PlayerBody_getLeftDirection(Actor *);
void PlayerEffects_playGrab(void *, s32);
void PlayerEffects_playSoundAtBody(void *, const char *);
s32 PlayerState_updateAll(Action *);
Vec getCameraDirection(void);
f32 simd_getY(s128);
s128 Vector_withHeight(s128, f32);
}

static inline f32 GetX(Vec v)
{
    f32 x;
    /* matching device: read the low word of the vector. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 Dot(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vmul(15, a, b, v);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return GetX(__builtin_mips5900_vaddbc(15, v, v, 4, v));
}

static inline Vec Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack four floats as two pairs of lanes. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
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

static inline void ResetOffset(Actor *body, Vec v)
{
    s128 flat = Vector_withHeight((s128)v, 0.0f);
    body->offset.path.value = flat;
    body->offset.path.end = flat;
    body->offset.path.start = flat;
    body->offset.path.time = body->offset.path.duration = 0.0f;
    f32 y = simd_getY((s128)v);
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
    Vec p = (Vec)Vector_withHeight(body->position.path.value, height);
    /* matching device: keep the owner in s0 and leave s1 to the vectors. */
    register Actor *owner asm("s0") = self->actor;
    body->difference = __builtin_mips5900_vsub(15, (Vec)point, p, p);
    self->point = __builtin_mips5900_vadd(15, self->point, body->step, p);
    ResetOffset(owner, self->offset);
}

extern "C" s32 PlayerHanging_hang(Action *self)
{
    Actor *actor = self->actor;
    self->time += game_pictureTime;
    if (--self->delay == 0)
        PlayerEffects_playGrab(actor->voice, 7);
    FollowPoint(self);

    Hit wall, ground;
    s32 blocked = 0;
    if (!self->supported) {
        Vec from = WithY((Vec)actor->position.path.value, actor->position.height.value);
        from = __builtin_mips5900_vadd(15, from, Pack(0.0f, 10.0f, 0.0f, 0.0f), from);
        Vec reach = __builtin_mips5900_vmulf(15, actor->facing, -3.0f, reach);
        Vec to = __builtin_mips5900_vadd(15, from, reach, from);
        LineHit_constructThick(&wall, from, to, 0, 0, 0, 1.0f);
        if (wall.hit)
            blocked = 1;
    } else if (self->time >= 0.15f) {
        blocked = 1;
    }

    s32 toward = 0.0f < Dot(getCameraDirection(), actor->facing);
    f32 speed = Dot(PlayerBody_getLeftDirection(actor), actor->facing);
    if (blocked
        || (!self->supported && PlayerBody_hasInput(actor, 2) && (speed >= 0.0f || !toward))
        || PlayerBody_hasInput(actor, 8)) {
        __builtin_memcpy(&self->next, &PlayerHanging_Step_BeginPullUp, sizeof(Handler));
        return PlayerState_updateAll(self);
    }
    if (self->supported)
        return 0;

    Vec from = __builtin_mips5900_vadd(15, self->point, actor->step, from);
    Vec up = __builtin_mips5900_vmulf(15, Up(), 5.0f, up);
    from = __builtin_mips5900_vadd(15, from, up, from);
    Vec to = __builtin_mips5900_vmulf(15, Up(), -10.0f, to);
    to = __builtin_mips5900_vadd(15, from, to, to);
    LineHit_construct(&ground, from, to, 0, 0, 0);
    if (!ground.hit
        || (PlayerBody_hasInput(actor, 2) && speed < 0.0f && self->time >= 0.25f)) {
        MoveBy(actor, Pack(0.0f, -2.0f, 0.0f, 0.0f));
        PlayerEffects_playSoundAtBody(actor->voice, D_00711248);
        return PlayerFall_create(actor, 0, 0.5f, -0.2f);
    }
    return 0;
}
