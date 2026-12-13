#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002801EC(s32, s32);                    /* extern */
M2C_UNK func_004D3474(void *, s32);                 /* extern */

void func_004D4EA0(void *arg0) {
    s32 temp_t6;
    s32 temp_t7;

    if (M2C_FIELD(arg0, s32 *, 0x98) <= 0) {
        temp_t6 = M2C_FIELD(arg0, s32 *, 0x2C);
        if (((u32) (temp_t6 - 2) >= 2U) && (temp_t6 != 0xB) && (temp_t6 != 5) && (temp_t6 != 9)) {
            temp_t7 = M2C_FIELD(arg0, s32 *, 0x34);
            M2C_FIELD(arg0, s32 *, 0x2C) = (s32) (temp_t6 + 1);
            if (temp_t7 != 0) {
                func_002801EC(M2C_FIELD(arg0, s32 *, 0x24), temp_t7);
            }
            func_004D3474(arg0, M2C_FIELD(arg0, s32 *, 0x2C));
            M2C_FIELD(arg0, f32 *, 0x16C) = 2.0f;
        }
    }
}
