#include "common.h"
#include "m2c_macros.h"

s32 func_003F7808(void *arg0, s32 *arg1, s32 *arg2) {
    *arg1 = M2C_FIELD(arg0, s32 *, 0x38);
    *arg2 = M2C_FIELD(arg0, s32 *, 0x3C);
    return 0;
}
