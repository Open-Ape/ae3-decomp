#include "common.h"

u8 func_00269E08(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

u8 func_0026AB00(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return func_00269E08(arg0[0], arg1, arg2, arg3, arg4);
}
