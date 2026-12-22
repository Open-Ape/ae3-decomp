#include "common.h"
#include "m2c_macros.h"

s32 func_00334700(s32, s32);                        /* extern */

s32 func_0059A55C(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x168) = func_00334700(M2C_FIELD(arg0, s32 *, 0x20), M2C_FIELD(arg0, s32 *, 0x168));
    return 0;
}
