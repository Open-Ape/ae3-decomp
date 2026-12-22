#include "common.h"

f32 func_001F7094(s32, s32, f32);                                /* extern */
f32 func_0036DA14(f32);                             /* extern */

f32 func_001F713C(s32 arg0, s32 arg1, f32 argf0) {
    return func_0036DA14(func_001F7094(arg0, arg1, argf0));
}
