#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0026B3A4(s32, M2C_UNK);                /* extern */

void func_002465D0(void *arg0) {
    s32 temp_t7;

    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x38);
    if (temp_t7 != 0) {
        func_0026B3A4(temp_t7, 0);
    }
}
