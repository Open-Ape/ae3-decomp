#include "common.h"
#include "m2c_macros.h"
extern f32 D_00635484;
extern void *D_006496F4;

void func_0026CD6C(f32 fparg0) {
    void *p = D_006496F4;

    M2C_FIELD(p, s32 *, 0x10) = 0;
    M2C_FIELD(p, s32 *, 0x14) = 0;
    M2C_FIELD(p, s32 *, 0x18) = 0;
    if (fparg0 != 0.0f) {
        M2C_FIELD(p, f32 *, 0x20) = (f32) (-1.0f / (fparg0 * D_00635484));
        M2C_FIELD(p, f32 *, 0x1C) = 1.0f;
    } else {
        M2C_FIELD(p, f32 *, 0x1C) = 0.0f;
        M2C_FIELD(p, f32 *, 0x20) = 0.0f;
    }
    M2C_FIELD(D_006496F4, s32 *, 0) = 2;
}
