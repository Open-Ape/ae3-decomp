#include "common.h"

/* matching device: enable VU0 registers for vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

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

static inline Vec WithY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: replace Y without unpacking the other three lanes. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

struct Hit {
    Vec point;
    u8 pad[0x1C];
    u8 hit;
};

extern "C" void LineHit_construct(Hit *, Vec, Vec, s32, s32, s32);

/* The two positions in the actor have identical track layouts. */
struct Position {
    VectorTrack path;
    ScalarTrack height;
};

struct Actor {
    u8 pad[0x10];
    Position position, offset;
    u8 padD0[0x10];
    Vec facing;
    u8 padF0[0x210];
    Vec target;
    Vec pad310;
    Vec up;
    u8 pad330[0xC];
    s32 mode;
    u8 pad340[0x90];
    u8 data[0x3A0];
    Vec difference, step;
};

struct Handler {
    s32 code, delta;
};

struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Handler next;
    s32 field34;
    u8 pending, flag, started, applied;
    u8 pad3C[4];
    Position position;
    s32 mode;
    u8 padA4[12];
    Vec point, offset;
};

struct Query {
    s32 type;
    f32 value;
    s32 flags;
};

extern "C" {
extern const Handler PlayerHanging_Step_BeginStand;
s32 player_getCharacter(Action *);
f32 PlayerBody_getMotionFrame(Actor *);
f32 easeInOutEarly(f32);
void PointTween_startFrom(Position *, Vec, Vec, s32, f32);
f32 simd_getY(Vec);
Vec Vector_withHeight(Vec, f32);
Vec VectorTween_update(VectorTrack *);
f32 Tween_update(f32 *);
void PlayerBody_readJoints(Actor *);
void PlayerEffects_makeStep(void *, s32);
void PlayerBody_land(Actor *);
f32 PlayerBody_getLeftLength(Actor *);
s32 PlayerBody_isMotionOver(Actor *);
s32 PlayerState_updateAll(Action *);
Action *PlayerStand_create(Actor *, s32);
Action *playerState_createFromInput(Actor *, Query *);
}

static inline Vec Point(Vec v)
{
    Words zw;
    /* matching device: preserve Z and set W to one. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(1.0f), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (Vec)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

static inline Vec Vertical(f32 y)
{
    Words xy, zw;
    /* matching device: pack the vertical displacement as two pairs of lanes. */
    asm("ppacw %0,%1,%1" : "=r"(zw) : "r"(0.0f));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(0.0f));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

static inline void ResetOffset(Actor *body, Vec v)
{
    Vec flat = Vector_withHeight(v, 0.0f);
    body->offset.path.value = flat;
    body->offset.path.end = flat;
    body->offset.path.start = flat;
    body->offset.path.time = body->offset.path.duration = 0.0f;
    f32 y = simd_getY(v);
    body->offset.height.value = y;
    body->offset.height.end = y;
    body->offset.height.start = y;
    body->offset.height.time = body->offset.height.duration = 0.0f;
}

extern "C" s32 PlayerHanging_pullUp(Action *self)
{
    Actor *actor = self->actor;
    f32 first, second, distance;
    if (!player_getCharacter(self)) {
        first = 16.0f;
        second = 31.0f;
        distance = -4.0f;
    } else {
        first = 13.0f;
        second = 26.0f;
        distance = 0.0f;
    }
    if (PlayerBody_getMotionFrame(actor) >= first) {
        if (!self->started) {
            Vec start = WithY(actor->position.path.value, actor->position.height.value);
            PointTween_startFrom(&self->position, start, self->point, (s32)easeInOutEarly, 0.15f);
            self->started = 1;
        }

        VectorTrack *path = &self->position.path;
        ScalarTrack *height = &self->position.height;
        self->position.path.end = WithY(self->point, 0.0f);
        self->position.height.end = simd_getY(self->point);
        Vec p = WithY(self->position.path.value, self->position.height.value);
        Vec flat = Vector_withHeight(p, 0.0f);
        actor->position.path.value = flat;
        actor->position.path.end = flat;
        actor->position.path.start = flat;
        actor->position.path.time = actor->position.path.duration = 0.0f;
        f32 y = simd_getY(p);
        /* matching device: retain X in t7 for the Y replacement below. */
        register Vec raw asm("t7") = self->position.path.value;
        actor->position.height.time = 0.0f;
        actor->position.height.value = y;
        /* matching device: clear the duration before loading the facing vector into vf2. */
        register Vec direction asm("vf2");
        asm("swc1 %2,%1\n\tlqc2 %0,%3"
            : "=j"(direction), "=m"(actor->position.height.duration)
            : "f"(0.0f), "m"(actor->facing), "m"(actor->position.height.time));
        /* matching device: load the Y bits into t6 after the facing vector. */
        register s32 word asm("t6");
        asm("lw %0,%1" : "=r"(word) : "m"(self->position.height.value), "j"(direction));
        /* matching device: reuse t7 for the low pair of lanes. */
        Pair low;
        asm("pextlw %0,%1,%2" : "=r"(low) : "r"(word), "0"(raw));
        p = (Vec)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Pair)raw, (Pair)raw), low);
        Vec delta = __builtin_mips5900_vsub(15, self->point, p, p);
        actor->position.height.end = y;
        actor->position.height.start = y;
        Vec back = __builtin_mips5900_vmulf(15, direction, distance, delta);
        self->offset = __builtin_mips5900_vadd(15, delta, back, delta);
        VectorTween_update(path);
        Tween_update(&height->time);
    }
    if (!self->applied && PlayerBody_getMotionFrame(actor) >= second) {
        /* matching device: keep the mode in t6 while t7 holds the flag. */
        register s32 mode asm("t6") = self->mode;
        actor->mode = mode;
        /* matching device: set the flag before completing the up vector. */
        asm("sb %1,%0" : "=m"(self->applied) : "r"(1));
        register Vec unit asm("vf0"); /* matching device: use the VU0 constant for world up. */
        /* matching device: build the up vector in vf1 with two masked writes. */
        register Vec up asm("vf1");
        up = __builtin_mips5900_vsub(13, unit, unit, up);
        actor->up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
        actor->target = Point(self->point);
        PlayerBody_readJoints(actor);
        PlayerEffects_makeStep(actor->data, 3);
        PlayerBody_land(actor);
    }

    Actor *body = self->actor;
    s128 point = (s128)self->point;
    f32 bodyY = body->position.height.value;
    Vec p = Vector_withHeight(body->position.path.value, bodyY);
    Actor *owner = self->actor;
    body->difference = __builtin_mips5900_vsub(15, (Vec)point, p, p);
    self->point = __builtin_mips5900_vadd(15, self->point, body->step, p);
    ResetOffset(owner, self->offset);
    if (PlayerBody_getLeftLength(actor) < 0.6f)
        self->flag = 1;
    if (self->pending) {
        if (PlayerBody_isMotionOver(actor)) {
            __builtin_memcpy(&self->next, &PlayerHanging_Step_BeginStand, sizeof(Handler));
            return PlayerState_updateAll(self);
        }
        return 0;
    }

    Vec step = WithY(actor->step, 0.0f);
    Vec forward = __builtin_mips5900_vmulf(15, actor->facing, 3.0f, p);
    Vec motion = __builtin_mips5900_vmulf(15, step, 4.0f, step);
    Vec extent = __builtin_mips5900_vadd(15, forward, motion, forward);
    Vec center = __builtin_mips5900_vadd(15, self->point, Vertical(5.0f), p);
    Vec b = __builtin_mips5900_vadd(15, center, extent, center);
    Vec a = __builtin_mips5900_vsub(15, center, extent, center);
    Hit result;
    LineHit_construct(&result, a, b, 0, 0, 0);
    Action *status;
    if (result.hit || PlayerBody_isMotionOver(actor)) {
        status = PlayerStand_create(actor, 0);
    } else {
        Query query;
        query.type = 0x34;
        query.value = 34.0f;
        query.flags = 0;
        status = playerState_createFromInput(actor, &query);
    }
    if (status)
        return (s32)status;
    /* matching device: keep the shared zero return separate from the action pointer. */
    asm("");
    return 0;
}
