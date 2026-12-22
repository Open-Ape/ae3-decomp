#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00276308(s32);                         /* extern */
s32 func_00572928(s32, void *, s32, s32);           /* extern */

s32 func_00572840(void *arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = func_00572928(arg0 + 8, arg0, arg0 + 0x10, arg1);
    if (temp_v0 != 0) {
        func_00276308(M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x14));
    }
    return temp_v0;
}
