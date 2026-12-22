#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002801EC(s32, s32);                    /* extern */

void func_00221180(void *arg0, s32 arg1) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x60);
    if (temp_t7 != 0) {
        func_002801EC(arg1, temp_t7);
        M2C_FIELD(arg0, s32 *, 0x60) = 0;
    }
}
