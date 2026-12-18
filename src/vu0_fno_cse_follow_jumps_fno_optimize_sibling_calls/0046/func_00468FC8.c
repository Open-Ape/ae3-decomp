/* matching device: -Os -G0 -mvu0-use-vf1-vf31 -fno-cse-follow-jumps -fno-optimize-sibling-calls keeps the two VU0 paths in their original order. */
#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

void func_00104470(void *, s32);
f32 func_001044B8(void *, s32);

typedef float v4sf __attribute__((vector_size(16)));
static inline s128 addVector(s128 a, s128 b)
{
    v4sf x = (v4sf)a, y = (v4sf)b;
    return (s128)__builtin_mips5900_vadd(15, x, y, x);
}

void func_00468FC8(void *self) {
    f32 velocity;
    /* matching device: keep the integrated height in f1 for the pack. */
    register f32 height asm("$f1");
    f32 step;
    s128 zeros;
    s128 offset;
    s32 state;

    /* matching device: the packed Y offset goes to vf2 for the addition. */
    register v4sf lane asm("vf2");
    state = -1;
    if (M2C_FIELD(self, u8 *, 0x78) == 0) {
        if (!(M2C_FIELD(self, f32 *, 0x6C) > 0.0f)) {
            state = M2C_FIELD(self, s32 *, 0x60);
        }
    }
    switch (state) {
    /* matching device: retain the lower state bound. */
    case -1: break;
    case 0:
        func_00104470(self, 1);
        M2C_FIELD(self, f32 *, 0x144) = 0.0f;
        M2C_FIELD(self, s128 *, 0xF0) = M2C_FIELD(self, s128 *, 0x130);
        M2C_FIELD(self, f32 *, 0x148) = 0.0f;
        break;
    case 1:
        step = M2C_FIELD(self, f32 *, 0x120);
        zeros = m2c_ee_ppacw_bits(0, 0);
        velocity = M2C_FIELD(self, f32 *, 0x144) + (M2C_FIELD(self, f32 *, 0x140) * step);
        M2C_FIELD(self, f32 *, 0x144) = velocity;
        height = M2C_FIELD(self, f32 *, 0x148) + (velocity * step);

        /* matching device: form the Y offset from the low word of the height. */
        offset = m2c_ee_ppacw_bits(zeros, m2c_ee_ppacw_bits(height, 0));
        /* matching device: store the scalar before transferring its packed offset. */
        asm("swc1 %2,%0\n\tqmtc2 %3,%1" : "=m"(M2C_FIELD(self, f32 *, 0x148)), "=j"(lane)
            : "f"(height), "r"(offset));
        M2C_FIELD(self, s128 *, 0xF0) = addVector((s128) M2C_FIELD(self, s128 *, 0x130), (s128)lane);
        if (M2C_FIELD(self, f32 *, 0x14C) < func_001044B8(self, 1)) {
            func_00104470(self, 1);
        }
        break;
    }
}
