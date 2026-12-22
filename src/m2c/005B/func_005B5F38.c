#include "common.h"
#include "m2c_macros.h"

s32 strlen(s32);                             /* extern */
M2C_UNK func_00626FB0();                            /* extern */
M2C_UNK func_00627600(s32, s32, s32);               /* extern */

s32 func_005B5F38(s32 arg0, s32 arg1, s32 arg2) {
    func_00626FB0(arg0, arg1);
    func_00627600(arg0, arg2, strlen(arg2));
    return arg0;
}
