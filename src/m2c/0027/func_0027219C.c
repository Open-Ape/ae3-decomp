#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_00649D40;

M2C_UNK *func_0027219C(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x58);
    if (temp_t7 != 0) {
        return (M2C_FIELD(arg0, s32 *, 0x5C) + (temp_t7 << 5)) - 0x20;
    }
    return &D_00649D40;
}
