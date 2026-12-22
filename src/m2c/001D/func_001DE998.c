#include "common.h"
#include "m2c_macros.h"

void func_001DE998(void *arg0) {
    s32 temp_t7;
    s32 temp_t7_2;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x1408) + 1;
    M2C_FIELD(arg0, s32 *, 0x1408) = temp_t7;
    if (temp_t7 >= 0x10) {
        M2C_FIELD(arg0, s32 *, 0x1408) = 0;
        temp_t7_2 = M2C_FIELD(arg0, s32 *, 0x140C) + 1;
        M2C_FIELD(arg0, s32 *, 0x140C) = temp_t7_2;
#ifdef VERSION_SCPS_15096
        if (temp_t7_2 >= 0x10) {
            M2C_FIELD(arg0, s32 *, 0x140C) = 0;
        }
#else
        if (temp_t7_2 >= 0xF) {
            M2C_FIELD(arg0, s32 *, 0x140C) = 0;
        }
#endif
    }
}
