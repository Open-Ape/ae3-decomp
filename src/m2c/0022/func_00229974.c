#include "common.h"

void *func_00252CD8(s32, s32, s32);               /* extern */
s32 func_00252E1C();                                /* extern */

void * func_00229974(s32 **arg0, s32 arg1) {
    s32 *temp_s0;

    temp_s0 = *arg0;
    return func_00252CD8(func_00252E1C(), *temp_s0, arg1);
}
