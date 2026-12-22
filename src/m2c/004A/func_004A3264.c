#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00276DF4(s32, s32, M2C_UNK, M2C_UNK);  /* extern */

s32 func_004A3264(void *arg0) {
    s32 temp_t7;
    s32 var_v0;

    var_v0 = 0;
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x2C);
    if (temp_t7 != 0) {
        func_00276DF4(M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x14), temp_t7, 0, 0);
        var_v0 = 1;
    }
    return var_v0;
}
