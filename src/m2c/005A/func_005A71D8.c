#include "common.h"
#include "m2c_macros.h"


void func_005A71D8(s32 arg0, void *arg1) {
    f32 zero = 0.0f;
    M2C_FIELD(arg1, s32 *, 0x21C) = (s32) (M2C_FIELD(arg1, s32 *, 0x21C) & ~0xCA);
    M2C_FIELD(arg1, f32 *, 0x224) = zero;
    M2C_FIELD(arg1, f32 *, 0x208) = zero;
    M2C_FIELD(arg1, f32 *, 0x20C) = zero;
    M2C_FIELD(arg1, f32 *, 0x214) = zero;
    M2C_FIELD(arg1, f32 *, 0x204) = 11.0f;
    M2C_FIELD(arg1, f32 *, 0x218) = zero;
    M2C_FIELD(arg1, f32 *, 0x210) = 27.0f;
    M2C_FIELD(arg1, f32 *, 0x220) = 50.0f;
}
