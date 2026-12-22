#include "common.h"
#include "m2c_macros.h"

void *func_00101584(M2C_UNK);                       /* extern */
void *func_0044E280(M2C_UNK);                       /* extern */
M2C_UNK func_00524194(void *, s32);                 /* extern */

void *func_005244A4(s32 arg0, s32 arg1) {
    void *temp_t7;
    void *temp_v0;
    void *var_s0;

    temp_v0 = func_00101584(0x30);
    var_s0 = temp_v0;
    if (temp_v0 == NULL) {
        var_s0 = func_0044E280(0x30);
    }
    temp_t7 = var_s0 + 0x10;
    if (temp_t7 != NULL) {
        func_00524194(temp_t7, arg1);
    }
    return var_s0;
}
