#include "common.h"
#include "m2c_macros.h"

extern f32 D_00635488;

s32 MGSBombEntity_onHit(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x84) = (s32) (M2C_FIELD(arg0, s32 *, 0x84) | 1);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (D_00635488 * 4.0f);
    return 1;
}
