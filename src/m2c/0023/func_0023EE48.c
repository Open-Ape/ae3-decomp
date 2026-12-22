#include "common.h"
#include "m2c_macros.h"

M2C_UNK memcpy(void *, s32, s32);            /* extern */
s32 strlen(s32);                             /* extern */

void func_0023EE48(void *arg0, s32 arg1, s32 arg2) {
    void *temp_s0;

    if (M2C_FIELD(arg0, u8 *, 0xC) != 0) {
        temp_s0 = arg0 + strlen(arg0 + 0xD);
        memcpy(temp_s0 + 0xD, arg1, arg2);
        M2C_FIELD((temp_s0 + arg2), s8 *, 0xD) = 0;
    }
}
