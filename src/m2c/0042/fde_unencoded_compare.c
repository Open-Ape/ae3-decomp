#include "common.h"
#include "m2c_macros.h"

s32 fde_unencoded_compare(s32 arg0, void *arg1, void *arg2) {
    s32 var_v0;
    u32 temp_t5;
    u32 temp_t7;

    temp_t5 = M2C_FIELD(arg1, u32 *, 8);
    var_v0 = 1;
    temp_t7 = M2C_FIELD(arg2, u32 *, 8);
    if (temp_t7 >= temp_t5) {
        var_v0 = (temp_t5 >= temp_t7) ? 0 : -1;
    }
    return var_v0;
}
