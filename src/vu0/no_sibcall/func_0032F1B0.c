/* matching device: folder uses -Os -G0 -mvu0-use-vf1-vf31 -fno-optimize-sibling-calls to preserve the call and scheduling pattern. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

#define FIELD(type, p, off) (*(type *)((u8 *)(p) + (off)))

static inline Words Pair(f32 x, f32 y)
{
    Words p;
    /* matching device: pack two scalar lanes in an EE register. */
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline Words Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy = Pair(x, y);
    Words zw = Pair(z, w);
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline f32 X(Vec v)
{
    f32 x;
    /* matching device: extract the low word without spilling to memory. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline Vec Sum(Vec v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

static inline Vec Scale(Vec v, f32 scale)
{
    return __builtin_mips5900_vmulf(15, v, scale, v);
}

static inline f32 Root(f32 x)
{
    f32 result;
    /* matching device: keep the two delay slots before the EE square root. */
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(result) : "f"(x));
    return result;
}

static inline Vec Norm(Vec v, Vec squared)
{
    /* matching device: use the VU constant register for the numerator. */
    register Vec z asm("vf0");
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(z, 8, squared, 1));
    return __builtin_mips5900_vmulf(15, v, inv, squared);
}

static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec Sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec Mul(Vec a, Vec b)
{
    return __builtin_mips5900_vmul(15, a, b, a);
}

void func_003563C8(void *, u128, f32, f32);

void func_0032F1B0(u8 *self, f32 a, f32 b)
{
    void *owner = FIELD(void *, self, 0x58);
    void *list = FIELD(void *, FIELD(void *, owner, 4), 0x40C);
    u128 start = FIELD(u128, owner, 0x50);
    if (FIELD(s32, list, 8) > 0) {
        void *entry = FIELD(void **, list, 4)[FIELD(s32, list, 0x1C)];
        Vec point = Add(FIELD(Vec, entry, 0x10), (Vec)Pack(0, -3, 0, 0));
        Vec dir = Sub(point, (Vec)start);
        FIELD(Vec, self, 0x390) = point;
        /* matching device: keep the direction calculation in its original VU register. */
        register Vec squared asm("vf2") = Sum(Mul(dir, dir));
        /* matching device: constrain the lifetime at the distance test. */
        __asm__("" : "+j"(squared));
        f32 limit = 35.0f;
        if (Root(X(squared)) > limit) {
            squared = Norm(dir, squared);
            /* matching device: retain the result in vf2 before scaling. */
            __asm__("" : "+j"(squared));
            /* matching device: use vf1 for the clamped target. */
            register Vec clamped asm("vf1") = Scale(squared, limit);
            /* matching device: keep the clamped length in vf1. */
            __asm__("" : "+j"(clamped));
            FIELD(Vec, self, 0x390) = Add((Vec)start, clamped);
        }
    } else {
        FIELD(u128, self, 0x390) = start;
    }
    func_003563C8(self + 0x60, FIELD(u128, self, 0x390), a, b);
}
