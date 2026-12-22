#include "common.h"
#include "m2c_macros.h"

s32 func_0023F4A0();                                /* extern */
M2C_UNK func_0023F6C4(s32, s32, s32);               /* extern */

void func_00275DD8(void *arg0, s32 arg1) {
    func_0023F6C4(func_0023F4A0(), arg1, M2C_FIELD(arg0, s32 *, 0x1C));
}
