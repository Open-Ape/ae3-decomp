/* Keeps an actor's head point away from nearby objects: up to five steps, each away from their average position. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* matching device: vf0.w supplies the numerator for vrsqrt. */
register Vec unit asm("vf0");

/* The vectors are passed around as 128-bit integers; only the arithmetic uses the vector unit. */
static inline s128 add(s128 a, s128 b)
{
    Vec x = (Vec)a, y = (Vec)b;
    Vec r = __builtin_mips5900_vadd(15, x, y, x);
    return (s128)r;
}

static inline s128 sub(s128 a, s128 b)
{
    Vec x = (Vec)a, y = (Vec)b;
    Vec r = __builtin_mips5900_vsub(15, x, y, x);
    return (s128)r;
}

static inline s128 scale(s128 a, f32 f)
{
    Vec x = (Vec)a;
    Vec r = __builtin_mips5900_vmulf(15, x, f, x);
    return (s128)r;
}

static inline s128 normalized(s128 a)
{
    Vec v = (Vec)a;
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return (s128)d;
}

static inline Words pack(f32 x, f32 y)
{
    Words r;
    /* matching device: pack the two scalar words directly. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

static inline s128 makeVec(f32 x, f32 y, f32 z, f32 w)
{
    Words hi = pack(z, w);
    Words lo = pack(x, y);
    Words r = __builtin_mips5900_ppacw(hi, lo);
    return (s128)r;
}

static inline s128 setY(s128 v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (s128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline s128 setW(s128 v, f32 w)
{
    Words hi;
    /* matching device: pack Z with the new W and keep X and Y. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(w), "r"(v));
    hi = __builtin_mips5900_prot3w(hi);
    return (s128)__builtin_mips5900_pcpyld((Pair)hi, (Pair)v);
}

/* Layouts and names inferred from the accesses below. */
struct Object {
    u8 pad[0x30];
    s128 pos;
};

struct Entry {
    Object *object;
    s32 key;
};

struct Actor {
    u8 pad[0x20];
    s128 pos;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x48C - 0x60];
    s32 flags;
    u8 pad490[0x790 - 0x490];
    s128 offset;
};

extern "C" {
void playerDebug_addSphere(s32, s128, f32, u8);
void FoundObjects_constructInSphere(void *, s128, f32, void *, u8);
void EntityHitList_destruct(void *);
}

/* Objects within a radius of a point. */
struct Nearby {
    Entry *entries;
    s32 count;
    s8 complete;

    Nearby(s128 center, void *skip, u8 mask, f32 radius) { FoundObjects_constructInSphere(this, center, radius, skip, mask); }
    ~Nearby() { EntityHitList_destruct(this); }
};

extern "C" void PlayerBody_keepOffObjects(Actor *self)
{
    if (self->flags & 8)
        return;
    s128 point = add(add(setY(self->pos, self->height), makeVec(0.0f, 8.0f, 0.0f, 0.0f)), self->offset);
    playerDebug_addSphere(3, point, 3.0f, 0);
    for (s32 i = 0; i < 5; i++) {
        Nearby nearby(point, 0, 16, 3.0f);
        s32 count = nearby.count;
        if (count == 0)
            return;
        s128 sum = 0;
        for (s32 j = 0; j < count; j++)
            sum = add(sum, nearby.entries[j].object->pos);
        s128 toward = setY(sub(scale(sum, 1.0f / count), point), 0.0f);
        s128 step = setW(scale(normalized(toward), -0.3f), 0.0f);
        self->offset = add(self->offset, step);
        point = add(point, step);
    }
}
