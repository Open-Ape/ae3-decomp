/* matching device: enable VU0 for the direction calculation. */
#include <stddef.h>
#include "common.h"
#include "m2c_macros.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");

static inline Vec SetY(s128 p, f32 y)
{
    Words lo;
    /* matching device: preserve X when setting the second lane. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    Pair hi = __builtin_mips5900_pcpyud((Pair)p, (Pair)p);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline Vec LengthSq(Vec v)
{
    Vec sq = __builtin_mips5900_vmul(15, v, v, v);
    sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
    return __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
}

static inline f32 GetX(Vec v)
{
    f32 x;
    /* matching device: extract the low word without conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"((s128)v));
    return x;
}

static inline Vec Normalize(Vec v, Vec sq)
{
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

/* Five quadwords are copied into the slot before the actor test. */
typedef struct { Vec direction; s128 rest[4]; } Hit;
typedef struct {
    void *actor;
    Hit hit;
    s32 active;
    Vec dir;
} Slot;

/* Offsets inferred from the position reads and the hit copy. */
typedef struct {
    u8 pad00[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x80];
    Vec facing;
    u8 padF0[0x260];
    Slot slot;
} Body;

s32 func_0033D2A4(void *, s32);

s32 func_0033D358(Body *self, void *actor, Hit *data)
{
    Slot *slot = &self->slot;
    /* matching device: return through t6 on each exit, redefining it after the call. */
    register s32 result asm("t6") = 0;
    if ((self->slot.active ^ 1) == 0) {
        return result;
    }

    self->slot.hit = *data;
    s32 accepted = func_0033D2A4(self, (s32)actor);
    result = 0;
    if (!accepted) {
        return result;
    }

    slot->actor = actor;
    if (!actor) {
        Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
        self->slot.dir = __builtin_mips5900_vsub(15, zero, self->facing, zero);
    } else {
        /* matching device: keep the loaded direction in vf5 for the nonzero path. */
        register Vec dir asm("vf5") = data->direction;
        /* matching device: use vf4 for the length test and reciprocal square root. */
        register Vec sq asm("vf4") = LengthSq(dir);
        Vec *dest;
        Vec pos = SetY(self->position, self->height);
        /* matching device: pass the scale bits through t4. */
        register f32 scale asm("t4") = -0.1f;
        /* matching device: broadcast only the low lane of vf2. */
        register Vec factor asm("vf2");
        /* matching device: compute the output address between the transfer and the facing load. */
        asm("qmtc2 %2,%0\n\taddiu %1,%3,%4"
            : "=j"(factor), "=r"(dest)
            : "r"(scale), "r"(self), "i"(offsetof(Body, slot.dir)));
        Vec facing = self->facing;
        /* matching device: keep the scaled facing in vf3 while forming the origin. */
        register Vec back asm("vf3") = __builtin_mips5900_vmulbc(15, facing, factor, 1, facing);
        Vec origin = __builtin_mips5900_vadd(15, pos, back, pos);
        /* matching device: merge the two normalized results in vf1. */
        register Vec normal asm("vf1");
        if (__builtin_sqrtf(GetX(sq)) != 0.0f) {
            /* matching device: keep both vectors live into the nonzero path. */
            asm("" : "+j"(sq) : "j"(dir));
            normal = Normalize(dir, sq);
        } else {
            Vec target = M2C_FIELD(actor, Vec *, 0x30);
            Vec offset = __builtin_mips5900_vsub(15, target, origin, origin);
            Vec flat = SetY((s128)offset, 0.0f);
            normal = Normalize(flat, LengthSq(flat));
        }
        *dest = normal;
    }
    slot->active = 1;
    result = 1;
    return result;
}
