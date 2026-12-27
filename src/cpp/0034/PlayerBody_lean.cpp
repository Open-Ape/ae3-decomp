/* Starts an interpolation towards x * angle, where x and z come from the vector of PlayerBody_getLeft. A negative z
   reduces the angle. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getZ(s128 v)
{
    return getX((s128)__builtin_mips5900_pcpyud((Pair)v, (Pair)(s128)0));
}

static inline s128 setY(s128 v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (s128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline f32 minimum(f32 a, f32 b)
{
    f32 r;
    /* matching device: keep the operand order of min.s. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 maximum(f32 a, f32 b)
{
    f32 r;
    /* matching device: schedule max.s after the angle has been scaled. */
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 absolute(f32 v)
{
    f32 r;
    /* matching device: schedule the absolute value before the constant load. */
    asm("abs.s %0,%1" : "=f"(r) : "f"(v));
    return r;
}

/* Layouts and names inferred from the accesses below. */
struct Interpolation {
    f32 time, duration;
    f32 (*curve)(f32);
    u8 padC[4];
    f32 value, from, to;
};

struct Actor {
    u8 pad[0x17C];
    Interpolation turn;
    u8 pad198[0x260 - 0x198];
    s128 field260;
    u8 pad270[0x7C8 - 0x270];
    s32 mode;
    f32 rate;
};

extern "C" {
f32 PlayerBody_getLeftLength(Actor *);
s128 PlayerBody_getLeft(Actor *);
s32 player_getCharacter();
f32 easeLinear(f32);

void PlayerBody_lean(Actor *self, f32 angle, f32 duration, f32 height, f32 rate)
{
    if (PlayerBody_getLeftLength(self) == 0.0f) {
        self->mode = 2;
        return;
    }
    s128 input = PlayerBody_getLeft(self);
    s32 kind = player_getCharacter();
    f32 x = getX(input);
    f32 z = getZ(input);
    if (kind == 1) {
        angle *= 0.75f;
        height = maximum(height - 3.0f, 0.0f);
    }
    if (z < 0.0f)
        angle *= 1.0f - absolute(z) * 0.5f;
    /* matching device: keep the first of the two stores to the timer. */
    *(volatile f32 *)&self->turn.time = 0.0f;
    self->turn.duration = duration;
    self->turn.curve = easeLinear;
    self->turn.from = self->turn.value;
    self->turn.to = x * angle;
    self->turn.time = minimum(0.0f, duration);
    self->field260 = setY(self->field260, height);
    self->mode = 2;
    self->rate = rate;
}
}
