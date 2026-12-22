#include "common.h"

void func_00109644(); /* static */

void func_00109578(s32 *arg0, int arg1, s128 arg2, void *arg3, s128 arg4, int arg5, int arg6) {
    s32 *var_s0;

    var_s0 = arg0;
    func_00109644((u8 *)var_s0 + (*arg0 * 0x90) + 0x10, arg1, arg2, arg3, arg4, arg5, arg6);
    *var_s0 += 1;
    return;
}
