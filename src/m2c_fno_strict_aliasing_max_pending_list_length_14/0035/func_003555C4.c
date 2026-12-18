/* matching device: folder flags -Os -G0 -fno-strict-aliasing --param max-pending-list-length=14 preserve the EE instruction order. */
/* matching device: -Os -G0 -fno-strict-aliasing for the EE instruction schedule. */
#include "common.h"
#include "m2c_ee_packed.h"
typedef float Vec __attribute__((vector_size(16)));

f32 func_0044C3A8(Vec);

void func_003555C4(u8 *self)
{
    *(f32 *)(self + 0x64) = 0.0f;
    *(s128 *)(self + 0xC0) = 0;
    f32 zero = *(f32 *)(self + 0x64);
    *(s128 *)(self + 0x70) = 0;
    *(s32 *)(self + 0x60) = 0;
    /* matching device: assemble the input vector from scalar lanes. */
    s128 base = m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, zero);
    /* matching device: retain low pair in t7. */
    register s128 lo asm("t7");
    *(f32 *)(self + 0xAC) = zero;
    *(f32 *)(self + 0xB4) = zero;
    *(s128 *)(self + 0x90) = 0;
    /* matching device: replace the second lane with zero. */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(zero), "r"(base));
    s128 vector = m2c_ee_pcpyld(m2c_ee_pcpyud(base, base), lo);
    *(f32 *)(self + 0xB0) = zero;
    *(s128 *)(self + 0x1A0) = vector;
    *(s128 *)(self + 0x80) = 0;
    *(s128 *)(self + 0x1C0) = vector;
    *(s128 *)(self + 0x1B0) = vector;
    *(f32 *)(self + 0xA4) = zero;
    *(f32 *)(self + 0xA0) = zero;
    *(f32 *)(self + 0x144) = zero;
    *(f32 *)(self + 0x14C) = zero;
    *(f32 *)(self + 0x148) = zero;
    *(f32 *)(self + 0x138) = zero;
    *(f32 *)(self + 0x134) = zero;
    *(f32 *)(self + 0x160) = zero;
    *(f32 *)(self + 0x168) = zero;
    *(f32 *)(self + 0x164) = zero;
    *(f32 *)(self + 0x154) = zero;
    *(f32 *)(self + 0x150) = zero;
    *(f32 *)(self + 0x17C) = zero;
    *(f32 *)(self + 0x184) = zero;
    *(f32 *)(self + 0x180) = zero;
    *(f32 *)(self + 0x170) = zero;
    *(f32 *)(self + 0x16C) = zero;
    *(f32 *)(self + 0x194) = zero;
    *(f32 *)(self + 0x190) = zero;
    f32 result = func_0044C3A8((Vec)base);
    *(f32 *)(self + 0x1DC) = result;
    *(f32 *)(self + 0x1E4) = result;
    *(s128 *)(self + 0x260) = 0;
    *(f32 *)(self + 0x1E0) = result;
    *(s128 *)(self + 0x250) = 0;
    *(f32 *)(self + 0x1D4) = zero;
    *(f32 *)(self + 0x1D0) = zero;
}
