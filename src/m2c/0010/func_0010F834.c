#include "common.h"
#include "m2c_macros.h"

s32 func_0023CAA4(void *, s32);                             /* extern */
s32 func_0025F0CC();                                /* extern */
M2C_UNK func_0025F250(s32, s32);                    /* extern */

void * func_0010F834(void *arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = func_0023CAA4(M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), s32 *, 0xFC), arg1);
    return func_0025F250(func_0025F0CC(), temp_s0);
}
