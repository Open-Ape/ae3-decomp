#include "common.h"
#include "m2c_macros.h"

M2C_UNK free(s32);                                  /* extern */

void func_004CE030(void *arg0) {
    s32 temp_a0;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0);
    if (((s32) (M2C_FIELD(arg0, s32 *, 8) - temp_a0) >> 3) == 0) {
        goto block_3;
    }
    free(temp_a0);
    return;
block_3:
    return;
}
