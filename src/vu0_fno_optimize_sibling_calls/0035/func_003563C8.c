/* matching device: enable VU0 for the direction and interpolation and retain the final call. */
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

#define FIELD(type, base, off) (*(type *)((u8 *)(base) + (off)))

static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec Sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec Scale(Vec a, f32 b)
{
    return __builtin_mips5900_vmulf(15, a, b, a);
}

static inline Vec Normalize(Vec v)
{
    /* matching device: vf0 holds the constant vector (0, 0, 0, 1). */
    register Vec z asm("vf0");
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(z, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

f32 func_0044C3A8(Vec);
/* This call passes the scalar in f12 along with the direction. */
void func_00355A50(s128 *, Vec, f32);

void func_003563C8(u8 *self, Vec target, f32 a, f32 b)
{
    Vec pos = (Vec)SetY(FIELD(u128, self, 0x10), FIELD(f32, self, 0x4C));
    Vec dir = Normalize(Sub(target, pos));
    f32 zero = 0;
    Words saved;
    Vec old = (Vec)SetY(FIELD(u128, self, 0x200), FIELD(f32, self, 0x23C));
    /* matching device: save the direction before blending, once the old vector and zero are ready. */
    asm volatile("qmfc2 %0,%1" : "=r"(saved) : "j"(dir), "r"(old), "f"(zero));
    Words result = (Words)Add(Scale(old, a), Scale(dir, b));
    FIELD(f32, self, 0x1F0) = FIELD(f32, self, 0x1F4) = zero;
    u128 flat = SetY((u128)result, zero);
    FIELD(u128, self, 0x200) = flat;
    FIELD(u128, self, 0x220) = flat;
    FIELD(u128, self, 0x210) = flat;
    f32 height = func_0044C3A8((Vec)result);
    FIELD(f32, self, 0x23C) = height;
    FIELD(f32, self, 0x244) = height;
    FIELD(f32, self, 0x240) = height;
    FIELD(f32, self, 0x234) = zero;
    FIELD(f32, self, 0x230) = zero;
    func_00355A50((s128 *)(self + 0xD0), (Vec)saved, 26.179935455322266f);
}
