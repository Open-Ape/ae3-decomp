#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038C6B4(s32);                         /* extern */

void func_002A820C(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x208);
    if (temp_t7 != 0) {
        func_0038C6B4(temp_t7);
    }
}
