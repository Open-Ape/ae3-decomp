#include "common.h"
#include "m2c_macros.h"

s32 func_001DC608(s32 arg0, void *arg1, s32 *arg2) {
    s32 temp_t6;

    temp_t6 = M2C_FIELD(arg1, s32 *, 8);
    if (temp_t6 < 0) {
        *arg2 = temp_t6 & 0x01FFFFFF;
        return 1;
    }
    return 0;
}
