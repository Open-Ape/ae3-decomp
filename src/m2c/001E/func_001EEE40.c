#include "common.h"
#include "m2c_macros.h"

s32 func_00370488();                                /* extern */

void func_001EEE40(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0xC) = func_00370488(arg0);
}
