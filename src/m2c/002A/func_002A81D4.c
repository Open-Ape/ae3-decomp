#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038C444(s32, s32);                    /* extern */

void func_002A81D4(void *arg0, s32 arg1) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x208);
    if (temp_t7 != 0) {
        func_0038C444(temp_t7, arg1 & 0xFF);
    }
}
