#include "common.h"
#include "m2c_macros.h"

s32 func_0037A8AC(s32);                             /* extern */

void func_0060F69C(void *arg0, s32 arg1) {
    if (func_0037A8AC(arg1) != 0) {
        M2C_FIELD(arg0, s32 *, 0xF0) = 0;
    }
}
