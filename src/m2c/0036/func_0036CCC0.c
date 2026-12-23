#include "common.h"
#include "m2c_macros.h"

const char *func_003E5C70();

s32 func_003E66A0(s32, s32, s32, s32);
const char *func_0036CCC0(s32 arg0, s32 arg1, s32 arg2) {
    if (func_003E66A0(arg0, arg1, arg2, 0) != 0) {
        return func_003E5C70(arg0, 1);
    }
    return NULL;
}
