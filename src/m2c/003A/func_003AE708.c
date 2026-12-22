#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003AD4E0(s32, s32, s32, s32);          /* extern */

void * func_003AE708(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    return func_003AD4E0(arg1, arg2, arg3, M2C_FIELD(arg0, s32 *, 8));
}
