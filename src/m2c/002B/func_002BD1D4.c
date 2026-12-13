#include "common.h"
#include "m2c_macros.h"

void *func_002BD32C(s32);                              /* extern */

void func_002BD1D4(s32 arg0, s128 arg1) {
    M2C_FIELD(func_002BD32C(arg0), s128 *, 0x20) = arg1;
}
