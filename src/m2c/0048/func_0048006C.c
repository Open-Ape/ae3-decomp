#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103DD8();                            /* extern */
M2C_UNK func_0010CD9C(s32);                         /* extern */

void func_0048006C(s32 arg0) {
    func_00103DD8(arg0);
    func_0010CD9C(arg0 + 0x130);
}
