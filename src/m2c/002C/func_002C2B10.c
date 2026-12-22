#include "common.h"
#include "m2c_macros.h"

s32 func_0038E4BC(s32, M2C_UNK *);                  /* extern */

void func_002C2B10(void *arg0, s32 arg1, M2C_UNK *arg2, s32 arg3) {
    s32 temp_v0;

    temp_v0 = func_0038E4BC(arg1, arg2);
    M2C_FIELD(arg0, s32 *, 4) = arg3;
    M2C_FIELD(arg0, s32 *, 0) = temp_v0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
}
