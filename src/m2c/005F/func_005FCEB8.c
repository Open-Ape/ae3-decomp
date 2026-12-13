#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003787E8(s32, s32, s32, s128);         /* extern */
s32 func_0037A8AC(s32);                             /* extern */

void func_005FCEB8(void *arg0, s32 arg1, s32 arg2, s128 arg3) {
    if (func_0037A8AC(arg1) != 0) {
        func_003787E8(M2C_FIELD(arg0, s32 *, 0x48), arg1, arg2, arg3);
    }
}
