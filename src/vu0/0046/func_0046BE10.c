/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector addition. */
#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

void func_00104470(void *, s32);

typedef float v4sf __attribute__((vector_size(16)));
static inline s128 addVector(s128 a, s128 b)
{
    v4sf x = (v4sf)a;
    return (s128)__builtin_mips5900_vadd(15, x, (v4sf)b, x);
}

void func_0046BE10(void *self) {
    f32 velocity;
    /* matching device: keep the new offset in f2 through the vector pack. */
    register f32 offset asm("$f2");
    f32 step;
    s128 high;
    s128 delta;
    s32 state;

    state = -1;
    if (M2C_FIELD(self, u8 *, 0x78) == 0) {
        if (!(M2C_FIELD(self, f32 *, 0x6C) > 0.0f)) {
            state = M2C_FIELD(self, s32 *, 0x60);
        }
    }
    switch (state) {
    case -1: break;
    case 0:
        func_00104470(self, 1);
        /* matching device: retain the order of the reset stores. */
        while (0) {}
        M2C_FIELD(self, f32 *, 0x170) = 0.0f;
        M2C_FIELD(self, f32 *, 0x16C) = 0.0f;
        break;
    case 1: {
        step = M2C_FIELD(self, f32 *, 0x120);
        high = m2c_ee_ppacw_bits(0, 0);
        velocity = M2C_FIELD(self, f32 *, 0x16C) + (M2C_FIELD(self, f32 *, 0x168) * step);
        M2C_FIELD(self, f32 *, 0x16C) = velocity;
        offset = M2C_FIELD(self, f32 *, 0x170) + (velocity * step);
        /* matching device: finish the scalar update before copying its bits. */
        __asm__("" : "+f"(offset));

        s128 low = m2c_ee_ppacw_bits(offset, 0);
        delta = m2c_ee_ppacw(high, low);

        M2C_FIELD(self, f32 *, 0x170) = offset;
        /* matching device: finish the float store before transferring the vector. */
        asm("" : "+r"(delta));
        M2C_FIELD(self, s128 *, 0xF0) = addVector((s128) M2C_FIELD(self, s128 *, 0xF0), delta);

        break;
    }
    }
}
