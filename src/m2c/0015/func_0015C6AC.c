#include "common.h"

s32 func_0015C694(s32 arg0, s32 arg1, s32 arg2);    /* static */

s32 func_0015C6AC(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;

    temp_s0 = func_0015C60C(arg0, arg1);
    return (temp_s0 | func_0015C694(arg0, arg1, arg2)) != 0;
}
