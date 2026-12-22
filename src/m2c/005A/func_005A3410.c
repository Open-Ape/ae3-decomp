#include "common.h"
#include "m2c_macros.h"

void func_005A3410(s32 arg0, void *arg1) {
    M2C_FIELD(arg1, s32 *, 0x21C) = (s32) (M2C_FIELD(arg1, s32 *, 0x21C) & ~0x40);
}
