#include "common.h"
#include "m2c_macros.h"

f32 fabsf(f32);

M2C_UNK func_001043E8(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK func_00104470(void *, M2C_UNK);             /* extern */
f32 func_001044B8(void *, M2C_UNK);                 /* extern */
M2C_UNK func_0010CD14(void *);                      /* extern */
M2C_UNK func_0010CD9C(void *);                      /* extern */
M2C_UNK func_0010F1B0(s32, M2C_UNK *);              /* extern */
extern M2C_UNK D_006C11C8;

void func_0048489C(void *arg0) {
    s32 state = -1;

    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        state = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (state) {
    case 0:
        M2C_FIELD(arg0, s8 *, 0x7B) = 0;
        func_0010CD14(arg0 + 0x16C0);
        func_00104470(arg0, 1);
        break;
    case 1: {
        f32 x = M2C_FIELD(arg0, f32 *, 0x140);
        f32 z = M2C_FIELD(arg0, f32 *, 0x160);
        M2C_FIELD(arg0, s8 *, 0x1E8) = 0;
        f32 damping = M2C_FIELD(arg0, f32 *, 0x120);
        f32 nextX = (x + (-x * damping)) * 0.95f;
        f32 nextZ = (z + (-z * damping)) * 0.95f;
        M2C_FIELD(arg0, f32 *, 0x140) = nextX;
        M2C_FIELD(arg0, f32 *, 0x160) = nextZ;
        if (fabsf(nextX + nextZ) < 30.0f) {
            func_0010F1B0(M2C_FIELD(arg0, s32 *, 0xE0), &D_006C11C8);
            func_0010CD9C(arg0 + 0x230);
            func_0010CD9C(arg0 + 0x310);
            func_0010CD9C(arg0 + 0x3F0);
            func_0010CD9C(arg0 + 0x4D0);
            func_00104470(arg0, 1);
        }
        break;
    }
    case 2: {
        f32 x = M2C_FIELD(arg0, f32 *, 0x140);
        f32 z = M2C_FIELD(arg0, f32 *, 0x160);
        f32 damping = M2C_FIELD(arg0, f32 *, 0x120);
        M2C_FIELD(arg0, f32 *, 0x140) = x + (-x * damping);
        M2C_FIELD(arg0, f32 *, 0x160) = z + (-z * damping);
        if (func_001044B8(arg0, 0) > 1.5f) {
            func_001043E8(arg0, 4, 1);
        }
        break;
    }
    }
}
