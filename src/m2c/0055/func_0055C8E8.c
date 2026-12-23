#include "common.h"
#include "m2c_macros.h"

int func_0055C920(void *, void *, void *, s32);

int func_0055C8E8(void *arg0, s32 arg1) {
    int result = func_0055C920(arg0 + 0x20, arg0, arg0 + 0x28, arg1);

    M2C_FIELD(arg0, s8 *, 0x32) = 0;
    return result;
}
