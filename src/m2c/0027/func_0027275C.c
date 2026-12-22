#include "common.h"
#include "m2c_macros.h"

s32 func_00284178();                                /* extern */
M2C_UNK func_00518F68(s32);                         /* extern */

void func_0027275C(s32 arg0) {
    if (func_00284178() == 0) {
        func_00518F68(arg0);
    }
}
