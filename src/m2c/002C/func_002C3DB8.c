#include "common.h"
#include "m2c_macros.h"

s32 func_002C3A18();                                /* extern */
s32 func_002C3AA8();                                /* extern */
s32 func_002C3B38();                                /* extern */

void func_002C3DB8(void *arg0) {
    s32 temp_s0;

    temp_s0 = func_002C3A18();
    M2C_FIELD(arg0, s32 *, 8) = func_002C3AA8();
    M2C_FIELD(arg0, s32 *, 0x28) = func_002C3B38();
    if (temp_s0 != 0) {
        M2C_FIELD(arg0, s32 *, 0x10) = (s32) ((temp_s0 >> 8) & 0xFF);
        M2C_FIELD(arg0, s32 *, 0x14) = (s32) ((temp_s0 >> 0x10) & 0xFF);
        M2C_FIELD(arg0, u32 *, 0x18) = (u32) ((u32) temp_s0 >> 0x18);
        M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (temp_s0 & 0xF);
    } else {
        M2C_FIELD(arg0, s32 *, 4) = 0;
        M2C_FIELD(arg0, s32 *, 0x10) = 0xF;
        M2C_FIELD(arg0, s32 *, 0x14) = 0;
        M2C_FIELD(arg0, u32 *, 0x18) = 0U;
        M2C_FIELD(arg0, s32 *, 0x1C) = 0xA;
        M2C_FIELD(arg0, s32 *, 0x20) = 0;
    }
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
}
