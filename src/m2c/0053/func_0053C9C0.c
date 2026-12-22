#include "common.h"
#include "m2c_macros.h"

void *func_00101584(M2C_UNK);                       /* extern */
void *func_0044E280(M2C_UNK);                       /* extern */
M2C_UNK func_00626FB0(void *, void *);              /* extern */

void *func_0053C9C0(s32 arg0, void *arg1) {
    void *temp_t7;
    void *temp_v0;
    void *var_s0;

    temp_v0 = func_00101584(0x18);
    var_s0 = temp_v0;
    if (temp_v0 == NULL) {
        var_s0 = func_0044E280(0x18);
    }
    temp_t7 = var_s0 + 0x10;
    if (temp_t7 != NULL) {
        func_00626FB0(temp_t7, arg1);
        M2C_FIELD(var_s0, s32 *, 0x14) = (s32) M2C_FIELD(arg1, s32 *, 4);
    }
    return var_s0;
}
