/* Updates an actor's velocity from its push direction and slows it down while it is fast. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* matching device: vf0.w supplies the numerator for vrsqrt. */
register Vec unit asm("vf0");

static inline Vec zero()
{
    return (Vec)__builtin_mips5900_por((Pair)(s128)0, (Pair)(s128)0);
}

static inline Vec scale(Vec v, f32 f)
{
    return __builtin_mips5900_vmulf(15, v, f, v);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Vec setY(Vec v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

/* Layouts and names inferred from the accesses below. */
struct Track {
    f32 time, duration;
    u8 pad8[8];
    Vec value, target, start;
};

struct Blend {
    f32 time, duration;
};

struct Actor {
    u8 pad[0x200];
    Track velocity;
    u8 pad240[0x460 - 0x240];
    f32 dt, rate;
    u8 pad468[0x7C0 - 0x468];
    f32 speed, acceleration;
    u8 pad7C8[0x7EC - 0x7C8];
    Blend push;
    u8 pad7F4[0x810 - 0x7F4];
    Vec direction;
};

extern "C" {
f32 Tween_getPart(Blend *, f32);
f32 Tween_update(Blend *);

void PlayerBody_updatePush(Actor *self)
{
    if (Tween_getPart(&self->push, self->push.time) < 1.0f) {
        f32 strength = Tween_update(&self->push);
        Vec v;
        if (Tween_getPart(&self->push, self->push.time) >= 1.0f)
            v = zero();
        else
            v = scale(scale(self->direction, strength), self->rate);
        self->velocity.target = self->velocity.start = self->velocity.value = setY(v, 0.0f);
        self->velocity.time = self->velocity.duration = 0.0f;
    }
    if (self->speed >= 3.0f) {
        self->speed += self->acceleration * self->dt;
        Vec v;
        if (self->speed < 3.0f)
            v = zero();
        else
            v = scale(normalized(self->velocity.value), self->speed * 0.5f);
        self->velocity.target = self->velocity.start = self->velocity.value = setY(v, 0.0f);
        self->velocity.time = self->velocity.duration = 0.0f;
    } else {
        self->speed = 0.0f;
    }
}
}
