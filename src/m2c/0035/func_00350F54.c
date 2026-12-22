#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0031AD24(void *);                      /* extern */
M2C_UNK func_00350D5C(s32, s32, void *);            /* extern */

s32 func_00350F54(s32 arg0, s32 arg1, void *arg2) {
    func_0031AD24(arg0 + 0x20);
    func_00350D5C(arg0, arg1, arg2);
    return arg0;
}
