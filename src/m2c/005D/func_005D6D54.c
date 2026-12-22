#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378678(s32);                         /* extern */

void func_005D6D54(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x410);
    if (temp_t7 != 0) {
        func_00378678(temp_t7);
    }
}
