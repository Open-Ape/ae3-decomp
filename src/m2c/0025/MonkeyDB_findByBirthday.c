#include "common.h"
#include "m2c_macros.h"

void *MonkeyDB_findByBirthday(void *arg0, s32 arg1, s32 arg2, s32 *arg3) {
    s32 temp_t7;
    s32 var_t5;
    void *temp_v0;

    var_t5 = *arg3;
loop_1:
    if (var_t5 >= M2C_FIELD(arg0, s32 *, 0)) {
        goto block_10;
    }
    temp_v0 = M2C_FIELD(arg0, s32 *, 4) + (var_t5 * 0x70);
    if (M2C_FIELD(temp_v0, s32 *, 0x58) == arg1) {
        goto block_4;
    }
    goto block_9;
block_4:
    if (M2C_FIELD(temp_v0, s32 *, 0x5C) == arg2) {
        goto block_7;
    }
    goto block_9;
block_7:
    *arg3 = var_t5 + 1;
    return temp_v0;
block_9:
    temp_t7 = *arg3 + 1;
    *arg3 = temp_t7;
    var_t5 = temp_t7;
    goto loop_1;
block_10:
    return NULL;
}
