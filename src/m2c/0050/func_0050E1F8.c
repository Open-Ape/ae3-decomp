#include "common.h"
#include "m2c_macros.h"

s32 func_0050E1F8(s32 arg0, void *arg1) {
    s32 var_v0;
    s8 temp_t6;

    temp_t6 = M2C_FIELD(arg1, s8 *, 0);
    var_v0 = 0;
    switch (temp_t6) {                              /* irregular */
    case 0x73:
        var_v0 = M2C_FIELD(arg1, s8 *, 1) - 0x2E;
        /* fallthrough */
    case 0x31:
        return var_v0;
    default:
        return 1;
    }
}
