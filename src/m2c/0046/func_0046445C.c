#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103DD8();                            /* extern */
M2C_UNK func_0010ACA8(s32);                         /* extern */
M2C_UNK func_0010CD9C(void *);                      /* extern */

void func_0046445C(s32 arg0) {
    func_00103DD8(arg0);
    func_0010ACA8(arg0 + 0x150);
    func_0010CD9C(arg0 + 0x28C0);
}
