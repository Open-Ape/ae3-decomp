#include "common.h"
#include "m2c_macros.h"

void func_004518D4(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x38) - 1;
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) ((temp_t7 < 0) ? 0 : temp_t7);
}
