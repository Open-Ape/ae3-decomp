#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0030FFD0(void *, s32);                 /* extern */
s32 func_0055B810(s32, void *, s32, s32);           /* extern */

s32 func_0055A1A0(void *arg0, s32 arg1) {
    s32 temp_t7;
    s32 temp_v0;

    temp_v0 = func_0055B810(arg0 + 8, arg0, arg0 + 0x10, arg1);
    if (temp_v0 != 0) {
        temp_t7 = M2C_FIELD(arg0, s32 *, 0x8C);
        if (temp_t7 != 0) {
            func_0030FFD0(M2C_FIELD(arg0, void **, 4), temp_t7);
        }
        M2C_FIELD(M2C_FIELD(arg0, void **, 4), s8 *, 0x52) = 0;
    }
    return temp_v0;
}
