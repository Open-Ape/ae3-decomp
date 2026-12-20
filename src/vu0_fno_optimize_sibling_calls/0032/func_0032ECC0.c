/* matching device: enable VU0 for interpolation and disable sibling calls for the final update. */
#include "common.h"
#include "m2c_macros.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

static inline u128 SetY(u128 p, f32 y)
{
    Words lo;
    /* matching device: keep X and replace the second lane. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    Pair hi = __builtin_mips5900_pcpyud((Pair)p, (Pair)p);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

u128 func_0032DDF4(void *, s32, f32);
f32 func_0044C3A8(u128);
void func_00355A50(void *, u128, f32);

/* The repeated triples appear to be position and height samples. */
void func_0032ECC0(u8 *self)
{
    void *owner = M2C_FIELD(self, void **, 0x58);
    /* matching device: carry the side address in a1 until the call. */
    register s32 *side asm("a1") = (s32 *)(self + 0x358);
    f32 dist = 1.2f;
    if (M2C_FIELD(self, s32 *, 0x364) <= 0) {
        dist = 1.0f;
    }
    /* matching device: delay the side load until after the distance test. */
    asm("" : "+r"(side) : : "memory");
    f32 zero = 0.0f;
    u128 target = func_0032DDF4(owner, *side, dist);
    u128 base = SetY(M2C_FIELD(self, u128 *, 0x70), M2C_FIELD(self, f32 *, 0xAC));
    Vec delta = __builtin_mips5900_vsub(15, (Vec)target, (Vec)base, (Vec)target);
    delta = __builtin_mips5900_vmulf(15, delta, 0.3f, delta);
    Vec point = __builtin_mips5900_vadd(15, (Vec)base, delta, (Vec)base);
    u128 flat = SetY((u128)point, zero);

    M2C_FIELD(self, f32 *, 0x64) = zero;
    M2C_FIELD(self, f32 *, 0x60) = zero;
    M2C_FIELD(self, u128 *, 0x70) = flat;
    M2C_FIELD(self, u128 *, 0x90) = flat;
    M2C_FIELD(self, u128 *, 0x80) = flat;
    f32 y = func_0044C3A8((u128)point);
    u128 origin = SetY(0, zero);
    M2C_FIELD(self, f32 *, 0xA4) = zero;
    M2C_FIELD(self, f32 *, 0xA0) = zero;
    M2C_FIELD(self, u128 *, 0x260) = origin;
    M2C_FIELD(self, u128 *, 0x280) = origin;
    M2C_FIELD(self, u128 *, 0x270) = origin;
    M2C_FIELD(self, f32 *, 0x254) = zero;
    M2C_FIELD(self, f32 *, 0x250) = zero;
    M2C_FIELD(self, f32 *, 0xAC) = y;
    M2C_FIELD(self, f32 *, 0xB4) = y;
    M2C_FIELD(self, f32 *, 0xB0) = y;
    void *model;
    y = func_0044C3A8(0);
    /* The model matrix row is read as u128: a vector-typed load would order against every store. */
    M2C_FIELD(self, f32 *, 0x29C) = y;
    M2C_FIELD(self, f32 *, 0x2A4) = y;
    M2C_FIELD(self, f32 *, 0x294) = zero;
    M2C_FIELD(self, f32 *, 0x2A0) = y;
    M2C_FIELD(self, f32 *, 0x290) = zero;
    model = M2C_FIELD(M2C_FIELD(self, void **, 0x58), void **, 4);
    func_00355A50(self + 0x130, M2C_FIELD(model, u128 *, 0xE0), 10.471973f);
}
