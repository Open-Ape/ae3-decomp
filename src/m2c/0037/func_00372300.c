#include "common.h"
#include "m2c_macros.h"

M2C_UNK memmove(s32, s32, M2C_UNK);           /* extern */

void func_00372300(void **arg0) {
    s32 temp_s0;
    s32 temp_s2;
    void *temp_s1;

    temp_s1 = *arg0;
    temp_s2 = M2C_FIELD(temp_s1, s32 *, 0);
    temp_s0 = M2C_FIELD(temp_s1, s32 *, 4);
    memmove(temp_s2, temp_s0, 0);
    M2C_FIELD(temp_s1, s32 *, 4) = (s32) (M2C_FIELD(temp_s1, s32 *, 4) - (((s32) (temp_s0 - temp_s2) >> 2) * 4));
}
