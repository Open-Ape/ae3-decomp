#include "common.h"

extern "C" s32 func_00269E08(s32, s32, s32, s32, s32);
extern "C" s32 func_0028A31C(...);
extern "C" s32 func_0028A53C(s32, s32);

extern "C" s32 func_0026AA28(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_16;
    s32 temp_2;
    s32 temp_2_2;
    s32 var_15;

    temp_2 = func_0028A31C();
    temp_16 = func_0028A53C(temp_2, arg1);
    temp_2_2 = func_0028A53C(temp_2, arg2);
    var_15 = 0;
    if ((temp_16 | temp_2_2) >= 0) {
        var_15 = func_00269E08(*arg0, temp_16, temp_2_2, arg3, arg4);
    }
    return var_15;
}
