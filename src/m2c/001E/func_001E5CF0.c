#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001E53D8();                 /* extern */
M2C_UNK func_004CBB5C();                      /* extern */

void func_001E5CF0(void *arg0, u32 arg1) {
    s32 temp_t6;
    void *temp_t7;

    func_004CBB5C(M2C_FIELD(arg0, void **, 0x18));
    temp_t6 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s32 *, 0x144);
    if (temp_t6 != 1) {
        goto block_3;
    }
    func_001E5A74(arg0, arg1);
block_2:
    temp_t7 = M2C_FIELD(arg0, void **, 0x18);
    M2C_FIELD(temp_t7, s32 *, 0x70) = (s32) M2C_FIELD(temp_t7, s32 *, 0x74);
    M2C_FIELD(temp_t7, s32 *, 0x8C) = (s32) M2C_FIELD(temp_t7, s32 *, 0x80);
    M2C_FIELD(temp_t7, s32 *, 0x9C) = (s32) M2C_FIELD(temp_t7, s32 *, 0x90);
    M2C_FIELD(temp_t7, s32 *, 0x18) = 0;
    return;
block_3:
    if (temp_t6 == 2) {
        goto block_5;
    }
    goto block_7;
block_5:
    func_001E5C74(arg0, arg1);
    goto block_2;
block_7:
#ifndef VERSION_SCPS_15096
    if (temp_t6 == 4) {
        goto block_9;
    }
    goto block_11;
block_9:
    func_001E5BB8(arg0, arg1);
    goto block_2;
block_11:
#endif
    if (temp_t6 != 3) {
        goto block_2;
    }
    func_001E53D8(arg0, arg1);
    goto block_2;
}
