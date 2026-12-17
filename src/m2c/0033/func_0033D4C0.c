#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"
s32 func_0033D358(void *, s32, s32);
s32 func_00350784();
extern s128 D_007104B0;

s32 func_0033D4C0(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 sp[0x10] __attribute__((aligned(16)));
    void *temp_s3;

    s32 x = arg2;
    s32 y = arg3;

    temp_s3 = M2C_FIELD(arg0, void **, 0x20);
    if (func_0033D358(temp_s3, arg1, arg3) != 0) {
        M2C_FIELD(sp, s32 *, 0x0) = 0;
        if (M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 (**)(void *, s32, s32, s32, void *), 0x1C)(arg0, arg1, x, y, sp) & 0xFF) {
            M2C_FIELD(temp_s3, s32 *, 0x3B0) = M2C_FIELD(sp, s32 *, 0x0);
        }
    }
    if (func_00350784(temp_s3 + 0x300) != 0) {
        if (M2C_FIELD(temp_s3, s32 *, 0x84C) != 8) {
            if ((M2C_FIELD(temp_s3, s32 *, 0x840) ^ 0xF) != 0) {
                if (EQ128((s128) M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s128 *, 0x10), (s128) D_007104B0) == 0) {
                    M2C_FIELD(temp_s3, s32 *, 0x3B0) = 1;
                }
            }
        }
    }
    return M2C_FIELD(temp_s3, s32 *, 0x3B0);
}
