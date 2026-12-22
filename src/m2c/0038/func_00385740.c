#include "common.h"
#include "m2c_macros.h"

s32 strlen(M2C_UNK *);                              /* extern */
M2C_UNK strncpy(void *, M2C_UNK *, M2C_UNK);        /* extern */

void func_00385740(void *arg0, M2C_UNK *arg1) {
    M2C_UNK *var_s1;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = arg1;
    M2C_FIELD(var_s0, s32 *, 0x140) = strlen(arg1);
    strncpy(var_s0, var_s1, 0x100);
    M2C_FIELD(var_s0, s8 *, 0x100) = 0;
    M2C_FIELD(var_s0, s32 *, 0x144) = 0;
    return;
}
