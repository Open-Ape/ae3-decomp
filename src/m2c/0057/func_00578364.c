#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003168C4(s32, M2C_UNK);                /* extern */
s32 func_005783BC(void *arg0, void *arg1, s32 *arg2, s32 arg3); /* static */

s32 func_00578364(void *arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = func_005783BC(arg0 + 8, arg0, arg0 + 0x10, arg1);
    if (temp_v0 != 0) {
        func_003168C4(M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x20), 0);
    }
    return temp_v0;
}
