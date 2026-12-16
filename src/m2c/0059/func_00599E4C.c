#include "common.h"
#include "m2c_macros.h"

void func_00599E4C(s32 arg0, void *arg1) {
    f32 zero = 0.0f;
    M2C_FIELD(arg1, f32 *, 0x208) = zero;
    M2C_FIELD(arg1, f32 *, 0x20C) = 0.03f;
    M2C_FIELD(arg1, f32 *, 0x214) = zero;
    M2C_FIELD(arg1, f32 *, 0x218) = 0.03f;
    M2C_FIELD(arg1, s32 *, 0x21C) = (s32) (M2C_FIELD(arg1, s32 *, 0x21C) & ~0x40);
    M2C_FIELD(arg1, f32 *, 0x224) = 0.5f;
    M2C_FIELD(arg1, f32 *, 0x204) = 4.0f;
    M2C_FIELD(arg1, f32 *, 0x210) = 20.0f;
    M2C_FIELD(arg1, f32 *, 0x220) = 40.0f;
}
