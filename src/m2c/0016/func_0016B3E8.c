#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(void *, s32))(M2C_UNK);       /* extern */
M2C_UNK func_0016B540(); /* extern */
M2C_UNK *func_001657F8();                   /* static */
extern void **(***D_0063D564)(M2C_UNK);

M2C_UNK *func_0016B3E8(s32 arg0, s32 arg1) {
    M2C_UNK *temp_v0;
    M2C_UNK *var_v0;

    temp_v0 = func_001657F8(0x180);
    if (temp_v0 != NULL) {
        func_0016B540(temp_v0, arg1, arg0, 0xFF);
        var_v0 = temp_v0;
    } else {
        var_v0 = NULL;
    }
    return var_v0;
}
