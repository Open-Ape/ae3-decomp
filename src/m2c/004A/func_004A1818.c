#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00276234(s32, s32);                    /* extern */

s32 func_004A1818(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_00276234(M2C_FIELD(arg0, s32 *, 0xC), arg3);
    return 1;
}
