#include "common.h"
#include "m2c_macros.h"

s32 func_0032D214(void);                                /* extern */
M2C_UNK func_003787E8(s32, s32, s32, s128);         /* extern */

void func_005FCAC8(void *arg0, s32 arg1, s32 arg2, s128 arg3) {
    if (arg1 == func_0032D214()) {
        func_003787E8(M2C_FIELD(arg0, s32 *, 0x40), arg1, arg2, arg3);
    }
}
