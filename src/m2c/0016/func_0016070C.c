#include "common.h"

s32 func_00166380(s32 *, s32, s32);                             /* extern */

s32 func_0016070C(s32 arg0, s32 arg1, s32 arg2) {
    return (func_00166380(arg0 + 0x30, arg1, arg2) != 0) ? 0 : 0x8000;
}
