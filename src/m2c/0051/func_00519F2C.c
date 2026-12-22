#include "common.h"
#include "m2c_macros.h"

M2C_UNK memmove();               /* extern */

s32 func_00519F2C(void *arg0, s32 arg1, s32 arg2) {
    memmove(arg1, arg2, M2C_FIELD(arg0, s32 *, 4) - arg2);
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) - (((s32) (arg2 - arg1) >> 2) * 4));
    return arg1;
}
