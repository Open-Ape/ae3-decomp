#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. Vectors travel as 128-bit integers and only
   become float vectors inside an operation. */
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Layouts inferred from the interpolation resets and the accesses below. */
struct VectorTrack { f32 time, duration; s32 curve, pad; u128 value, start, end; };
struct ScalarTrack { f32 time, duration; s32 curve; f32 value, start, end; };
struct Track { VectorTrack path; ScalarTrack height; };

struct Actor {
    u8 pad0[0x10];
    Track position;
    u8 pad70[0x860 - 0x70];
    u128 reference;
};

struct FloorLimit { u8 pad0[4]; Actor *actor; };

extern "C" {
f32 func_0044C3A8(u128);
u128 func_0047DACC(u128, f32);
}

static inline f32 GetX(u128 v)
{
    f32 x;
    /* matching device: read the low word of the 128-bit register. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 GetY(u128 v) { return GetX((u128)__builtin_mips5900_prot3w((Words)v)); }

static inline u128 WithY(u128 v, f32 y)
{
    Pair xy;
    /* matching device: interleave the new Y with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(zw, xy);
}

static inline void SetPosition(Actor *actor, u128 v)
{
    u128 flat = func_0047DACC(v, 0.0f);
    actor->position.path.value = flat;
    actor->position.path.end = flat;
    actor->position.path.start = flat;
    actor->position.path.time = actor->position.path.duration = 0.0f;
    f32 y = func_0044C3A8(v);
    actor->position.height.value = y;
    actor->position.height.end = y;
    actor->position.height.start = y;
    actor->position.height.time = actor->position.height.duration = 0.0f;
}

/* Keep the actor at most 26 units above the reference point. */
extern "C" void func_00588E54(FloorLimit *self)
{
    Actor *actor = self->actor;
    f32 top = GetY(actor->reference) + 26.0f;
    u128 position = WithY(actor->position.path.value, actor->position.height.value);
    if (top - GetY(position) < 0.0f)
        SetPosition(actor, WithY(position, top));
}
