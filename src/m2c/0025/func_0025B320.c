#include "common.h"
#include "m2c_macros.h"

void func_0025B320(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x40) - 1;
    M2C_FIELD(arg0, s32 *, 0x40) = temp_t7;
    if (temp_t7 < 0) {
        M2C_FIELD(arg0, s32 *, 0x40) = 7;
    }
}
