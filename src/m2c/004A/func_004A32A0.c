#include "common.h"
#include "m2c_macros.h"

s32 func_0017C39C(s32, s32);                        /* extern */

s32 func_004A32A0(void *arg0) {
    return func_0017C39C(M2C_FIELD(arg0, s32 *, 0x24), M2C_FIELD(arg0, s32 *, 0x28)) == 0;
}
