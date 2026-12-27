#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 keeps the straight-line move in VU0 registers. */
typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the straight and curved motion actions. */
struct Body {
    u8 pad00[0x40];
    Vec position;
};
struct Owner {
    u8 pad00[0x14];
    Body *body;
    u8 pad18[4];
    void *events;
    u8 pad20[0x50];
    f32 dt;
};
struct Action {
    u8 pad00[4];
    Owner *owner;
    u8 pad08[8];
    Vec start, end;
    u8 mode;
    f32 length, progress;
};

extern "C" {
const void *monkeyBody_getMoveMotion(Owner *, u8);
s32 Puppet_setMotion(Body *, const void *, s32, s32, f32);
void Puppet_applyMotions(Body *);
f32 Puppet_getMotionLength(Body *, s32, s32);
f32 monkeyBody_getSpeed(Owner *, u8);
void *monkeyBody_placeOnSurface(Owner *, s128);
void Puppet_turnTo(Body *, s128);
void MonkeyFootSteps_update(void *, void *, s32);
}

static inline f32 low(Vec v)
{
    f32 x;
    /* matching device: extract the low lane without conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 length3(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(low(d));
}

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Vec blend(Vec start, Vec end, f32 t)
{
    Vec a = __builtin_mips5900_vmulf(15, start, 1.0f - t, start);
    Vec b = __builtin_mips5900_vmulf(15, end, t, end);
    return __builtin_mips5900_vadd(15, a, b, a);
}

/* Moves the monkey a step further on a straight line to its end point, walking, running or swimming, and leaves unused
 * time of the frame for the next way. */
extern "C" s32 monkey_StraightProcess_update(Action *p, s32 flags)
{
    Owner *owner = p->owner;
    Body *body = owner->body;
    if ((flags & 1) == 1 || bool((flags >> 1) & 1))
        return 1;

    f32 progress = p->progress;
    f32 zero = 0.0f;
    if (progress == zero) {
        p->start = body->position;
        p->length = length3(sub(p->end, p->start));
        if (p->length < 2.0f)
            return 2;
        if (Puppet_setMotion(body, monkeyBody_getMoveMotion(owner, p->mode), 0, 0, zero))
            Puppet_applyMotions(body);
        Puppet_getMotionLength(body, 0, 0);
    }

    f32 speed = monkeyBody_getSpeed(owner, p->mode);
    p->progress += speed * owner->dt / p->length;
    if (p->progress < 1.0f) {
        Vec point = blend(p->start, p->end, p->progress);
        void *effect = monkeyBody_placeOnSurface(owner, (s128)point);
        Vec delta = sub(p->end, p->start);
        Puppet_turnTo(body, (s128)delta);
        void *events = owner->events;
        MonkeyFootSteps_update(events, effect, p->mode);
        return 0;
    }
    monkeyBody_placeOnSurface(owner, (s128)p->end);
    owner->dt = (p->progress - 1.0f) * p->length / speed <? owner->dt;
    return 2;
}
