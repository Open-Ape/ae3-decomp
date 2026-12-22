#include "common.h"
#include "m2c_macros.h"

s32 func_002410F8();                                /* extern */
M2C_UNK func_00241200(s32, s32, s32);               /* extern */

void func_00275E64(void *arg0, s32 arg1) {
    func_00241200(func_002410F8(), arg1, M2C_FIELD(arg0, s32 *, 0x1C));
}
