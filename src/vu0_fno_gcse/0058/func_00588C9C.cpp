#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. Vectors travel as 128-bit integers and only
   become float vectors inside an operation. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* Layouts inferred from the interpolation resets and the accesses below. */
struct VectorTrack { f32 time, duration; s32 curve, pad; u128 value, start, end; };
struct ScalarTrack { f32 time, duration; s32 curve; f32 value, start, end; };
struct Track { VectorTrack path; ScalarTrack height; };

struct Actor {
    u8 pad0[0x10];
    Track position;
};

struct RangeLimit { u8 pad0[4]; Actor *actor; u8 pad8[0xB0 - 8]; u128 center; };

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

static inline u128 WithY(u128 v, f32 y)
{
    Pair xy;
    /* matching device: interleave the new Y with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(zw, xy);
}

static inline u128 Add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a); }
static inline u128 Sub(u128 a, u128 b) { return (u128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a); }
static inline u128 Scale(u128 v, f32 f) { return (u128)__builtin_mips5900_vmulf(15, (Vec)v, f, (Vec)v); }

/* matching device: one variable holds every step of the squared length. */
static inline f32 Length(u128 v)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, (Vec)v, (Vec)v, (Vec)v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(GetX((u128)d));
}

/* matching device: the squared length and the result share one variable. */
static inline u128 Normalize(u128 v)
{
    Vec r, t = (Vec)v;
    r = __builtin_mips5900_vmul(15, t, t, r);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    r = __builtin_mips5900_vmulf(15, t, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, r, 1)), r);
    return (u128)r;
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

/* Keep the actor within 300 units of the center on the ground plane; returns 1 when it had to be moved. */
/* matching device: -fno-gcse keeps the squared length in one register. */
extern "C" s32 func_00588C9C(RangeLimit *self)
{
    Actor *actor = self->actor;
    f32 limit = 300.0f;
    u128 center = self->center;
    u128 offset = WithY(Sub(WithY(actor->position.path.value, actor->position.height.value), center), 0.0f);
    if (Length(offset) > limit) {
        SetPosition(actor, WithY(Add(center, Scale(Normalize(offset), limit)), actor->position.height.value));
        return 1;
    }
    return 0;
}
