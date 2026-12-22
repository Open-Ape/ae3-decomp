#include "common.h"

void func_001096A0(void *, s32, s128, s128, s32, s32, f32); /* static */

void func_00109600(s32 *arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4, s32 arg5, f32 argf0) {
    s32 *var_s0;

    var_s0 = arg0;
    func_001096A0((u8 *)var_s0 + (*arg0 * 0x90) + 0x10, arg1, arg2, arg3, arg4, arg5, argf0);
    *var_s0 += 1;
    return;
}
