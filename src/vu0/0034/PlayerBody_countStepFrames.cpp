/* matching device: -mvu0-use-vf1-vf31 enables the EE vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline u128 add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, unit); }
static inline u128 scale(u128 v, f32 f) { return (u128)__builtin_mips5900_vmulf(15, (Vec)v, f, unit); }

/* matching device: the squared length and the result share one variable. */
static inline u128 normalize(u128 q)
{
    Vec v = (Vec)q;
    Vec d;
    d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return (u128)d;
}

static inline u128 setY(u128 v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline u128 make(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack pairs of floats without a stack copy. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

/* Layout inferred from the probe calls and the field accesses. */
struct Hit {
    Vec point, normal;
    s32 fields[3];
    u8 hit;
};

struct Actor {
    u8 pad0[0x20];
    u128 position;
    u8 pad30[0x5C - 0x30];
    f32 height;
    u8 pad60[0x210 - 0x60];
    u128 velocity;
    u8 pad220[0x840 - 0x220];
    s32 mode;
    u8 pad844[8];
    s32 busy;
    u8 pad850[0x89C - 0x850];
    s32 blockedFrames;
};

extern "C" {
void LineHit_constructThick(Hit *, u128, u128, s32, s32, s32, f32);
void playerDebug_addCapsule(s32, u128, u128, u8, f32);
}

/* Counts the frames in which the actor pushes against a step: clear at head height and blocked near the feet. */
extern "C" void PlayerBody_countStepFrames(Actor *self, u8 blocked)
{
    if (!blocked) {
        self->blockedFrames = 0;
        return;
    }
    if (self->busy)
        return;
    /* matching device: separate tests keep the two mode comparisons. */
    if (self->mode != 0x16)
        if (self->mode != 0x15)
            return;

    u128 direction = normalize(self->velocity);
    /* matching device: the read order of height, reach and position fixes the schedule. */
    f32 height = self->height;
    u128 near = scale(direction, 2.5f);
    u128 chest = make(0.0f, 11.009999275f, 0.0f, 0.0f);
    u128 base = setY(self->position, height);
    u128 from = add(base, chest);
    Hit high;
    LineHit_constructThick(&high, add(from, near), add(from, scale(direction, 4.0f)), 0, 0, 0, 4.0f);

    bool step = false;
    if (!high.hit) {
        u128 low = add(base, make(0.0f, 3.01f, 0.0f, 0.0f));
        u128 end = add(low, scale(direction, 4.0f));
        Hit hit;
        LineHit_constructThick(&hit, low, end, 0, 0, 0, 2.0f);
        playerDebug_addCapsule(6, low, end, 0, 2.0f);
        step = hit.hit != 0;
    }
    if (step)
        self->blockedFrames++;
}
