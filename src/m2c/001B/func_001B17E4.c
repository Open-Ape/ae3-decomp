#include "common.h"
#include "m2c_macros.h"

void func_001B17E4(void *arg0) {
    s32 temp_t7;

    if (M2C_FIELD(arg0, u8 *, 0x28) != 0) {
        temp_t7 = M2C_FIELD(arg0, s32 *, 0x2C) + 1;
        M2C_FIELD(arg0, s32 *, 0x2C) = temp_t7;
        if (temp_t7 >= 8) {
            M2C_FIELD(arg0, s32 *, 0x2C) = 0;
        }
    }
}
