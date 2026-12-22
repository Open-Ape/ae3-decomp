#include "common.h"
#include "m2c_macros.h"

s32 func_00181BD0(void *arg0) {
    s32 var_v0;
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0);
    var_v0 = 0;
    if (temp_t7 != NULL) {
        var_v0 = M2C_FIELD(temp_t7, s32 *, 0x7C) - M2C_FIELD(arg0, s32 *, 0xC);
    }
    return var_v0;
}
