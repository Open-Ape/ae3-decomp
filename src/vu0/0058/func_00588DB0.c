/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* The stack result has a position at 0 and a flag at 0x2C. */
void func_0029023C(void *, s128, s128, s32, s32, s32);

static inline s128 Add(s128 a, s128 b)
{
    Vec x = (Vec)a;
    Vec y = (Vec)b;
    return (s128)__builtin_mips5900_vadd(15, x, y, x);
}

void func_00588DB0(void *self)
{
    u8 result[0x30] __attribute__((aligned(16)));
    s128 point;
    s128 high;
    void *model;
    f32 zero = 0.0f;
    f32 drop = -30.0f;
    s128 zw;
    s128 xy;
    zw = m2c_ee_ppacw_bits(zero, zero);
    xy = m2c_ee_ppacw_bits(drop, zero);

    model = M2C_FIELD(self, void **, 4);
    s128 base = M2C_FIELD(model, s128 *, 0x20);
    f32 height = M2C_FIELD(model, f32 *, 0x5C);
    s128 low;
    s128 offset = m2c_ee_ppacw(zw, xy);
    /* matching device: replace the Y lane with the scalar height. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(height), "r"(base));
    point = m2c_ee_pcpyld(m2c_ee_pcpyud(base, base), low);
    func_0029023C(result, point, Add(point, offset), 0, 0, 0);
    if (M2C_FIELD(result, u8 *, 0x2C)) {
        high = m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, M2C_FIELD(result, s128 *, 0)));
        M2C_FIELD(self, s128 *, 0xC0) = M2C_FIELD(self, s128 *, 0xB0);
        M2C_FIELD(self, s128 *, 0xB0) = M2C_FIELD(result, s128 *, 0);
        M2C_FIELD(model, s128 *, 0x310) = m2c_ee_pcpyld(high, M2C_FIELD(result, s128 *, 0));
    }
}
