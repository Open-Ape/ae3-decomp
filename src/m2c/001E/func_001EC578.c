#include "common.h"
#include "m2c_macros.h"

void func_001EC578(void **arg0, s32 arg1) {
    M2C_FIELD(*arg0, s32 *, 0x30) = arg1;
    return;
}
