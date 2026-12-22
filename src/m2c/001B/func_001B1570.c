#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002801EC(s32, s32);                    /* extern */

void func_001B1570(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x20);
    if (temp_t7 != 0) {
        func_002801EC(temp_t7, M2C_FIELD(arg0, s32 *, 0x24));
    }
}
