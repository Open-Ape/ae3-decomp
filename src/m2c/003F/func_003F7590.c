#include "common.h"
#include "m2c_macros.h"

s32 func_00402780(s64, s32);                        /* extern */

s32 func_003F7590(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x2CC) = arg1;
    if (M2C_FIELD(arg0, s32 *, 0) >= 0x10) {
        return func_00402780(M2C_FIELD(arg0, s64 *, 0xA0), (s32) (M2C_FIELD(arg0, s32 *, 0x30) * arg1) / 100);
    }
    return -1;
}
