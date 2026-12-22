#include "common.h"
#include "m2c_macros.h"

s32 func_00402780(s64, s32);                        /* extern */

s32 func_003F76E0(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = (s32) M2C_FIELD(arg0, s32 *, 4);
    return func_00402780(M2C_FIELD(arg0, s64 *, 0xA0), M2C_FIELD(arg0, s32 *, 0x30));
}
