#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;

s32 func_002B5BF4(s32, s32);
s32 func_00362178(const Name *);
extern f32 D_00692670[4];
extern f32 D_00692680[4];
extern Name D_006F7690;

void func_002B6AF8(void *state)
{
    Name name;
    f32 offset = -0.04f;
    f32 scale, phase, value, amplitude;
    s32 i, remaining;

    if (M2C_FIELD(state, s32 *, 0x178))
        offset = 0.0f;

    i = 0;
    scale = M2C_FIELD(state, f32 *, 0x16C);
    do {
        /* matching device: add the byte offset first in the indexed EE address. */
        u32 delta = i * sizeof(f32);
        void *row = (void *)(delta + (u32)state);
        M2C_FIELD(row, f32 *, 0x14C) = (D_00692670[i] + offset) * scale;
        M2C_FIELD(row, f32 *, 0x15C) = D_00692680[i] * scale;
        ++i;
    } while (i < 4);

    if (M2C_FIELD(state, u8 *, 0x190)) {
        phase = M2C_FIELD(state, f32 *, 0x170) * 1.92f;
        M2C_FIELD(state, f32 *, 0x170) = phase;
        if (phase >= 1.0f) {
            name = D_006F7690;
            func_00362178(&name);
            M2C_FIELD(state, f32 *, 0x170) = 0.0f;
            M2C_FIELD(state, s32 *, 0x17C) = func_002B5BF4((s32)state, M2C_FIELD(state, s32 *, 0x17C));
            remaining = M2C_FIELD(state, s32 *, 0x174);
            if (remaining == 0) {
                M2C_FIELD(state, u8 *, 0x190) = 0;
            } else {
                M2C_FIELD(state, f32 *, 0x170) = 0.05f;
                M2C_FIELD(state, f32 *, 0x1C0) = 2.0f;
                M2C_FIELD(state, f32 *, 0x1F8) = 1.0f;
                M2C_FIELD(state, f32 *, 0x1C4) = 0.23f;
                M2C_FIELD(state, s32 *, 0x174) = remaining - 1;
            }
        }
    }

    value = M2C_FIELD(state, f32 *, 0x1C0);
    if (value > 1.0f)
        M2C_FIELD(state, f32 *, 0x1C0) = value - M2C_FIELD(state, f32 *, 0x1C4);
    else if (value < 1.0f)
        M2C_FIELD(state, f32 *, 0x1C0) = value + M2C_FIELD(state, f32 *, 0x1C4);

    amplitude = M2C_FIELD(state, f32 *, 0x1F8) * 0.23f;
    M2C_FIELD(state, f32 *, 0x1F8) = amplitude;
    M2C_FIELD(state, f32 *, 0x1C4) *= 0.88f;
    if (amplitude <= 0.0001f)
        M2C_FIELD(state, f32 *, 0x1F8) = 0.0f;
}
