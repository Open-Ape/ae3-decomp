#include "common.h"
#include "m2c_macros.h"

int func_0056A6E0(void *, void *, void *, s32);

int func_0056A6A8(void *arg0, s32 arg1) {
    int result = func_0056A6E0(arg0 + 8, arg0, arg0 + 0x10, arg1);

    M2C_FIELD(arg0, s8 *, 0x30) = 0;
    return result;
}
