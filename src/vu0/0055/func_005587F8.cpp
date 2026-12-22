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
void *func_0030FFD0(Actor *, u16 **);
Timer func_003138C4(Model *, const Name *, f32);
/* matching device: memory-typed vector parameters here. */
s128 func_004C1B3C(void *, Vec, Vec, u16 ***);
s128 func_00313084(Result *, s128, u16 **);
/* matching device: plain quadword parameters here. */
f32 func_004748AC(s128, s128);
f32 func_00313B34(Timer *, s32);
s32 func_00313A88(Timer *);
f32 func_00313B20(Timer *);
void func_00276234(Model *, Vec *);
void func_00313A74(Timer *, f32);

s32 func_005587F8(Action *self, s32 flags)
{
    Actor *actor = self->actor;
    Model *model = actor->model;
    if ((flags >> 1) & 1) {
        func_0030FFD0(actor, self->hit);
        return 1;
    }

    Timer *timer = &self->timer;
    if (!timer->model) {
        *timer = func_003138C4(model, &self->animation, 1.0f);
        self->start = model->position;
        void *map = actor->map;
        if (map) {
            Vec step;
            if (self->fixedDistance) {
                step = scale((Vec)model->direction, 30.0f);
            } else {
                Limits *limits = actor->limits;
                f32 speed = __builtin_sqrtf(func_004748AC(actor->motion, actor->motion));
                speed = clamp(speed, limits->shortest, limits->longest);
                step = scale(scale((Vec)model->direction, speed), func_00313B34(timer, 0));
            }
            self->end = func_004C1B3C(map, (Vec)self->start, add((Vec)self->start, step), &self->hit);
            Result result;
            self->end = func_00313084(&result, self->end, self->hit);
        } else {
            self->end = self->start;
        }
        return 0;
    }
    if (!func_00313A88(timer)) {
        f32 remaining = 1.0f - func_00313B20(timer) / func_00313B34(timer, 0);
        if (remaining >= 0.0f) {
            f32 t = remaining * remaining;
            Vec point = add(scale((Vec)self->end, 1.0f - t), scale((Vec)self->start, t));
            func_00276234(model, &point);
        }
        if (func_00313B20(timer) > func_00313B34(timer, 1) &&
            func_00313B20(timer) < func_00313B34(timer, 2))
            func_00313A74(timer, func_00313B34(timer, 2));
        return 0;
    }
    func_0030FFD0(actor, self->hit);
    return 2;
}
}
