#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00627428(s32, s32);                    /* extern */
M2C_UNK func_00627550(s32, void **);                /* extern */
M2C_UNK func_00627688(s32, M2C_UNK, s8);            /* extern */

s32 func_00628090(s32 arg0, s8 arg1, void **arg2) {
    func_00626F40(arg0);
    func_00627428(arg0, M2C_FIELD(*arg2, s32 *, -0xC) + 1);
    func_00627688(arg0, 1, arg1);
    func_00627550(arg0, arg2);
    return arg0;
}
