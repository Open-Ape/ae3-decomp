#include "common.h"

extern "C" s32 func_003447B0(s32);
extern "C" s32 func_003448CC(s32, s32, s128, s32);

extern "C" s32 func_0034485C(s32 arg0, s32 arg1, s128 arg2) {
    s32 var_15;

    if ((func_003447B0(arg1) == -1) || (var_15 = 1, (func_003448CC(arg0, arg1, arg2, 1) == 0))) {
        var_15 = 0;
    }
    return var_15;
}
