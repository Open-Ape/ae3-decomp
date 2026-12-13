#include "common.h"
#include "m2c_macros.h"

s32 func_0025F430(void **arg0, s32 arg1)
{
    s32 var_v0;
    void *temp_t7;

    temp_t7 =
        M2C_FIELD(M2C_FIELD(*(s32 *)((arg1 * 4) + M2C_FIELD(*arg0, s32 *, 0x14)), void **, 4), void **, 0x28);
    var_v0 = 0;
    if (temp_t7 != NULL) {
        var_v0 = M2C_FIELD(temp_t7, s32 *, 0x20);
    }
    return var_v0;
}
