#include "common.h"

namespace {
/* Names inferred from the timer, distance limits and map queries. */
typedef float Vec __attribute__((vector_size(16)));
struct Name { s128 lo, hi; };
struct Model { u8 pad[0x40]; s128 position, direction; };
struct Limits { u8 pad[0x368]; f32 longest; u8 pad36C[0x48]; f32 shortest; };
struct Actor {
    u8 pad[8];
    Limits *limits;
    u8 padC[8];
    Model *model;
    u8 pad18[0x18];
    void *map;
    u8 pad34[0x2C];
    s128 motion;
};
struct Timer { Model *model; f32 markers[6]; s32 count; f32 speed, inverse; };
struct Action {
    void *vt;
    Actor *actor;
    u8 pad8[8];
    Name animation;
    s128 start, end;
    bool fixedDistance;
    u16 **hit;
    Timer timer;
};
struct Result { s128 point; void *object; };

static inline Vec scale(Vec v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline f32 atLeast(f32 a, f32 b)
{
    f32 r;
    /* matching device: one-instruction maximum. */
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 atMost(f32 a, f32 b)
{
    f32 r;
    /* matching device: one-instruction minimum. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 clamp(f32 v, f32 low, f32 high) { return atMost(atLeast(v, low), high); }
}

extern "C" {
void *monkeyBody_findTriangle(Actor *, u16 **);
Timer MonkeyMotion_construct(Model *, const Name *, f32);
/* matching device: memory-typed vector parameters here. */
s128 navTriangle_followLine(void *, Vec, Vec, u16 ***);
s128 MonkeyGround_findOnTriangle(Result *, s128, u16 **);
/* matching device: plain quadword parameters here. */
f32 Vector_dot(s128, s128);
f32 MonkeyMotion_getTriggerTime(Timer *, s32);
s32 MonkeyMotion_isOver(Timer *);
f32 MonkeyMotion_getTime(Timer *);
void Puppet_setPosition(Model *, Vec *);
void MonkeyMotion_setTime(Timer *, f32);

/* Slides the monkey forward, slower and slower, while the slip motion plays: 30 units if the flag at +50 is set,
 * otherwise as far as its speed carries it. */
s32 monkey_SlipProcess_update(Action *self, s32 flags)
{
    Actor *actor = self->actor;
    Model *model = actor->model;
    if ((flags >> 1) & 1) {
        monkeyBody_findTriangle(actor, self->hit);
        return 1;
    }

    Timer *timer = &self->timer;
    if (!timer->model) {
        *timer = MonkeyMotion_construct(model, &self->animation, 1.0f);
        self->start = model->position;
        void *map = actor->map;
        if (map) {
            Vec step;
            if (self->fixedDistance) {
                step = scale((Vec)model->direction, 30.0f);
            } else {
                Limits *limits = actor->limits;
                f32 speed = __builtin_sqrtf(Vector_dot(actor->motion, actor->motion));
                speed = clamp(speed, limits->shortest, limits->longest);
                step = scale(scale((Vec)model->direction, speed), MonkeyMotion_getTriggerTime(timer, 0));
            }
            self->end = navTriangle_followLine(map, (Vec)self->start, add((Vec)self->start, step), &self->hit);
            Result result;
            self->end = MonkeyGround_findOnTriangle(&result, self->end, self->hit);
        } else {
            self->end = self->start;
        }
        return 0;
    }
    if (!MonkeyMotion_isOver(timer)) {
        f32 remaining = 1.0f - MonkeyMotion_getTime(timer) / MonkeyMotion_getTriggerTime(timer, 0);
        if (remaining >= 0.0f) {
            f32 t = remaining * remaining;
            Vec point = add(scale((Vec)self->end, 1.0f - t), scale((Vec)self->start, t));
            Puppet_setPosition(model, &point);
        }
        if (MonkeyMotion_getTime(timer) > MonkeyMotion_getTriggerTime(timer, 1) &&
            MonkeyMotion_getTime(timer) < MonkeyMotion_getTriggerTime(timer, 2))
            MonkeyMotion_setTime(timer, MonkeyMotion_getTriggerTime(timer, 2));
        return 0;
    }
    monkeyBody_findTriangle(actor, self->hit);
    return 2;
}
}
