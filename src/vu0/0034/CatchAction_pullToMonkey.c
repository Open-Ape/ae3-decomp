/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the instruction schedule. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));

static inline u128 SetY(u128 point, f32 y)
{
    Words lo;
    /* matching device: replace the second word while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(point));
    Double hi = __builtin_mips5900_pcpyud((Double)point, (Double)point);
    return (u128)__builtin_mips5900_pcpyld(hi, (Double)lo);
}

static inline Vec Scale(Vec v, f32 scale)
{
    return __builtin_mips5900_vmulf(15, v, scale, v);
}

static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec Sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

f32 Tween_update(f32 *);
/* matching device: take the four returned words as one packed integer. */
s128 CatchAction_getPullPlace(void *);
u128 Vector_withHeight(u128, f32);
f32 simd_getY(Vec);

static inline u128 Position(void *owner)
{
    return SetY(M2C_FIELD(owner, u128 *, 0x20), M2C_FIELD(owner, f32 *, 0x5C));
}

/* Position and scale are inferred from the lane insert and vector products. */
void CatchAction_pullToMonkey(void *self)
{
    void *owner = M2C_FIELD(self, void **, 0x20);
    if (M2C_FIELD(M2C_FIELD(owner, void **, 0x40C), s32 *, 8)) {
        f32 zero = 0.0f;
        Tween_update(&M2C_FIELD(self, f32 *, 0xE0));
        u128 from = Position(owner);
        f32 t = M2C_FIELD(self, f32 *, 0xEC);
        Vec target = (Vec)CatchAction_getPullPlace(self);
        u128 current = M2C_FIELD(owner, u128 *, 0x20);
        /* matching device: keep the second Y word in t5 until the lane insert. */
        register f32 y asm("t5") = M2C_FIELD(owner, f32 *, 0x5C);
        Vec scaled = Scale(target, t);
        /* matching device: keep the point and height live through the first scale. */
        __asm__("" : "+j"(scaled) : "r"(y), "r"(current));
        Vec point = Add(Scale((Vec)from, 1.0f - t), scaled);
        Vec delta = Scale(Sub(point, (Vec)SetY(current, y)), M2C_FIELD(owner, f32 *, 0x464));
        u128 flat = Vector_withHeight((u128)delta, zero);
        M2C_FIELD(owner, u128 *, 0x210) = flat;
        M2C_FIELD(owner, u128 *, 0x230) = flat;
        M2C_FIELD(owner, u128 *, 0x220) = flat;
        M2C_FIELD(owner, f32 *, 0x204) = zero;
        M2C_FIELD(owner, f32 *, 0x200) = zero;
        f32 length = simd_getY(delta);
        M2C_FIELD(owner, f32 *, 0x24C) = length;
        M2C_FIELD(owner, f32 *, 0x254) = length;
        M2C_FIELD(owner, f32 *, 0x250) = length;
        M2C_FIELD(owner, f32 *, 0x244) = zero;
        M2C_FIELD(owner, f32 *, 0x240) = zero;
    }
}
