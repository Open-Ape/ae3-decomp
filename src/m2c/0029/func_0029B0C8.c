#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002A9174(s32);                         /* extern */

void func_0029B0C8(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x114);
    if (temp_t7 != 0) {
        func_002A9174(temp_t7);
    }
}
