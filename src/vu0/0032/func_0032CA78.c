/* matching device: folder enables the VU0 vector registers. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));

static inline u128 SetY(u128 value, f32 y)
{
    Words low;
    /* matching device: insert the new Y lane while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(value));
    Double hi = __builtin_mips5900_pcpyud((Double)value, (Double)value);
    return (u128)__builtin_mips5900_pcpyld(hi, (Double)low);
}

typedef int Lanes __attribute__((vector_size(16)));

static inline Lanes Pair(f32 x, f32 y)
{
    Lanes p;
    /* matching device: pack two scalar lanes without a stack conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Lanes zw = Pair(z, w);
    Lanes xy = Pair(x, y);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

#define FIELD(type, base, off) (*(type *)((u8 *)(base) + (off)))

s32 func_00341118(void *, u128 *, u128, f32);
f32 func_0044C3A8(Vec);

s32 func_0032CA78(u8 *self)
{
    f32 zero = 0.0f;
    u128 pos = SetY(FIELD(u128, self, 624), FIELD(f32, self, 684));
    s32 result = func_00341118(self + 112, &pos, Pack(zero, 17.1f, zero, zero), 10.0f);
    u128 point = pos;
    u128 horizontal = SetY(point, zero);
    FIELD(f32, self, 608) = FIELD(f32, self, 612) = zero;
    FIELD(u128, self, 640) = FIELD(u128, self, 656) = FIELD(u128, self, 624) = horizontal;
    f32 height = func_0044C3A8((Vec)point);
    FIELD(f32, self, 672) = FIELD(f32, self, 676) = zero;
    FIELD(f32, self, 688) = FIELD(f32, self, 692) = FIELD(f32, self, 684) = height;
    return result;
}
