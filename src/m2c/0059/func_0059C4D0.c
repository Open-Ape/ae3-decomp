#include "common.h"
#include "m2c_macros.h"

s32 func_003501C8(void *, const void *, s32, s32);
extern s32 D_00697208;

void func_0059C4D0(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_s0;
    s32 temp_v0;
    void *temp_s1;
    void *temp_t6;

    var_s0 = arg3;
    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    temp_v0 = func_003501C8(temp_s1, arg1, arg2, arg3);
    M2C_FIELD(arg0, s8 *, 0x1D3) = temp_v0;
    if ((s8)temp_v0 != 0) {
        temp_t6 = M2C_FIELD(temp_s1, void **, 0x40C);
        var_s0 = M2C_FIELD(*(s32 *)((M2C_FIELD(temp_t6, s32 *, 0x1C) * 4) + M2C_FIELD(temp_t6, s32 *, 4)), s32 *, 0x70);
    }
    M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x40C), s32 *, 0x18) = var_s0;
    M2C_FIELD(arg0, s8 *, 0x1D0) = (s8) ((u32) (var_s0 - 0xD) < 3U);
    M2C_FIELD(arg0, s8 *, 0x1D1) = (s8) (var_s0 == 0xC);
    M2C_FIELD(arg0, s32 *, 0x14C) = (s32) (D_00697208 + 0x120);
    M2C_FIELD(arg0, u8 *, 0x17D) = 1;
}
