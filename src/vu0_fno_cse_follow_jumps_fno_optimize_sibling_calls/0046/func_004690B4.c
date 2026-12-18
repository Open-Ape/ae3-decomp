/* matching device: -Os -G0 -mvu0-use-vf1-vf31 -fno-cse-follow-jumps -fno-optimize-sibling-calls keeps the two VU0 paths in their original order. */
#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

void func_00104470(void *, s32);
f32 func_001044B8(void *, s32);

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: pack the scalar offset into the Y lane. */
#define EE_ppacw(a, b) m2c_ee_ppacw_bits(a, b)
static inline s128 EE_vadd_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vadd(15, x, y, x); }
void func_004690B4(void *arg0) {
    f32 duration;
    f32 initialHeight;
    f32 velocity;
    f32 initialVelocity;
    /* matching device: keep the integrated height in f1 for the pack. */
    register f32 height asm("$f1");
    f32 step;
    s128 initialZeros;
    s128 initialOffset;
    s128 zeros;
    s128 offset;
    s32 state;

    /* matching device: the packed Y offset goes to vf2 in both cases. */
    register v4sf lane asm("vf2");
    state = -1;
    if (M2C_FIELD(arg0, u8 *, 0x78) == 0) {
        if (!(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
            state = M2C_FIELD(arg0, s32 *, 0x60);
        }
    }
    switch (state) {
    /* matching device: retain the lower state bound. */
    case -1: break;
    case 0: {
        func_00104470(arg0, 1);
        /* matching device: load the origin into a vector register independently of the zero pair. */
        v4sf origin = (v4sf)M2C_FIELD(arg0, s128 *, 0x130);
        asm("" : "+j"(origin));
        duration = M2C_FIELD(arg0, f32 *, 0x14C);
        initialVelocity = M2C_FIELD(arg0, f32 *, 0x140) * duration;
        initialZeros = EE_ppacw(0, 0);
        M2C_FIELD(arg0, f32 *, 0x144) = initialVelocity;
        initialHeight = initialVelocity * duration * 0.5f;
        initialOffset = EE_ppacw(initialZeros, EE_ppacw(initialHeight, 0));
        /* matching device: store the scalar before transferring its packed offset. */
        asm("swc1 %2,%0\n\tqmtc2 %3,%1" : "=m"(M2C_FIELD(arg0, f32 *, 0x148)), "=j"(lane)
            : "f"(initialHeight), "r"(initialOffset));
        M2C_FIELD(arg0, s128 *, 0xF0) = EE_vadd_xyzw((s128)origin, (s128)lane);
        break;
    }
    case 1:
        step = M2C_FIELD(arg0, f32 *, 0x120);
        zeros = EE_ppacw(0, 0);
        velocity = M2C_FIELD(arg0, f32 *, 0x144) - (M2C_FIELD(arg0, f32 *, 0x140) * step);
        M2C_FIELD(arg0, f32 *, 0x144) = velocity;
        height = M2C_FIELD(arg0, f32 *, 0x148) - (velocity * step);

        offset = EE_ppacw(zeros, EE_ppacw(height, 0));
        /* matching device: store the scalar before transferring its packed offset. */
        asm("swc1 %2,%0\n\tqmtc2 %3,%1" : "=m"(M2C_FIELD(arg0, f32 *, 0x148)), "=j"(lane)
            : "f"(height), "r"(offset));
        M2C_FIELD(arg0, s128 *, 0xF0) = EE_vadd_xyzw((s128) M2C_FIELD(arg0, s128 *, 0x130), (s128)lane);
        if (M2C_FIELD(arg0, f32 *, 0x14C) < func_001044B8(arg0, 1)) {
            func_00104470(arg0, 1);
        }
        break;
    }
}
