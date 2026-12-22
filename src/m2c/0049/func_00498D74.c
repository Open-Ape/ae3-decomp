#include "common.h"
#include "m2c_macros.h"

void func_00498D74(void *arg0) {
    s32 *temp_t5;
    s32 temp_t6;
    s32 temp_t7;

    temp_t5 = M2C_FIELD(arg0, s32 **, 8);
    temp_t7 = *temp_t5 + M2C_FIELD(arg0, s32 *, 0x14);
    *temp_t5 = temp_t7;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x10);
    if (temp_t6 < temp_t7) {
        *temp_t5 = temp_t6;
    }
}
