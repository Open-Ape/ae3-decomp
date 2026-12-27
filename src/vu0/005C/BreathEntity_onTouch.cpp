#include "game/entity/BreathEntity.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: a hit that is filled in with integer fields; vector fields change the order of the stores. */
struct HitWords {
    s128 direction, position;
    f32 power;
    s128 kind;
    s64 serial;
};

extern "C" {
extern s64 D_006A2F28;
extern s128 D_007167F0;
Entity *getGenie(void);
s32 entity_existsAndIsPlayer(Entity *);
}

/* matching device: accumulate the three squared components in the low lane. */
static inline Vec squared(Vec v)
{
    Vec m = __builtin_mips5900_vmul(15, v, v, v);
    m = __builtin_mips5900_vaddbc(11, m, m, 2, m);
    return __builtin_mips5900_vaddbc(15, m, m, 4, m);
}

static inline Vec normal(Vec v)
{
    /* matching device: read the architectural VU zero and one lanes. */
    register Vec zero asm("vf0");
    Vec sum = squared(v);
    return __builtin_mips5900_vmulf(15, v,
        __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(zero, 8, sum, 1)), v);
}

static inline Vec flatten(Vec v)
{
    s128 low;
    /* matching device: insert zero in the second lane. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(0), "r"(v));
    s128 bits = (s128)v;
    Pair high = __builtin_mips5900_pcpyud((Pair)bits, (Pair)bits);
    s128 result = (s128)__builtin_mips5900_pcpyld(high, (Pair)low);
    return (Vec)result;
}

extern "C" void BreathEntity_onTouch(BreathEntity *self, Entity *actor, s32 shape, s32 otherShape, s128 position)
{
    s32 match = actor == getGenie();
    if (entity_existsAndIsPlayer(actor) || match) {
        Vec a = self->middle.position;
        Vec b = self->start.position;
        Vec direction = normal(flatten(__builtin_mips5900_vsub(15, a, b, b)));
        HitWords hit;
        s64 serial = D_006A2F28++;
        /* matching device: keep the serial live until the final store through msg. */
        HitWords *msg = &hit;
        hit.position = 0;
        hit.direction = (s128)direction;
        hit.power = 10.0f;
        hit.kind = D_007167F0;
        msg->serial = serial;
        actor->onHit(self, shape, (const Hit *)msg);
        self->touchPosition = position;
        self->touching = 1;
    }
}
