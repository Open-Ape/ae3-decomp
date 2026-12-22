#include "common.h"
#include "m2c_macros.h"

s32 func_00402780(s64, s32);                        /* extern */

s32 func_003F76A0(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0);
    if (temp_t7 != 0x80) {
        M2C_FIELD(arg0, s32 *, 4) = temp_t7;
        M2C_FIELD(arg0, s32 *, 0) = 0x80;
        return func_00402780(M2C_FIELD(arg0, s64 *, 0xA0), 0);
    }
    return -1;
}
