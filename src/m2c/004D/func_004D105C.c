#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00258398(M2C_UNK **);                  /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */

M2C_UNK **func_004D105C(s32 arg0) {
    M2C_UNK **temp_v0;
    M2C_UNK **var_v0;

    temp_v0 = func_0041B800(0x290);
    func_00258398(temp_v0);
    var_v0 = NULL;
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, s32 *, 0x94) = arg0;
        var_v0 = temp_v0;
    }
    return var_v0;
}
