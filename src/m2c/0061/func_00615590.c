#include "common.h"
#include "m2c_macros.h"

void **func_00221644();                             /* extern */

void func_00615590(void *arg0, s32 arg1) {
    if (arg1 == func_00221644()) {
        M2C_FIELD(arg0, s8 *, 0x5D) = 1;
    }
}
