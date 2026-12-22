#include "common.h"
#include "m2c_macros.h"

void func_00239630(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0) != 0) {
        M2C_FIELD(arg0, s32 *, 0x10) = 0;
        M2C_FIELD(arg0, s32 *, 0) = 2;
    }
}
