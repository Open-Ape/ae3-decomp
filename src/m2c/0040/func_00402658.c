#include "common.h"
#include "m2c_macros.h"

extern s32 (*D_0072C610)(void *, s32, s32, s32);

s32 func_00402658(void *arg0) {
    s32 temp_a2;
    u32 temp_a3;

    temp_a2 = M2C_FIELD(arg0, s32 *, 0x10);
    temp_a3 = M2C_FIELD(arg0, u32 *, 0xC);
    func_003FBCE8(0x18, (M2C_FIELD(arg0, u8 *, 0) << 0x18) | (M2C_FIELD(arg0, s32 *, 4) & 0xFF0000) | (M2C_FIELD(arg0, s32 *, 0x14) & 0xFF00) | ((u32) (temp_a2 & 0xFF0000) >> 0x10), (temp_a2 << 0x10) | ((temp_a3 >> 8) & 0xFFFF), (temp_a3 << 0x18) | (M2C_FIELD(arg0, s32 *, 8) & 0xFFFFFF));
    return 0;
}
