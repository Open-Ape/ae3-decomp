#include "common.h"
#include "m2c_macros.h"

s32 func_0020B0F4(M2C_UNK);                         /* extern */
s32 func_00275ED4(s32, M2C_UNK);                    /* extern */
struct Name;

s32 func_00318304(void *arg0) {
    s32 var_s0;

    var_s0 = 0;
    if (func_00275ED4(M2C_FIELD(arg0, s32 *, 0x14), 0) != 0) {
        var_s0 = func_0020B0F4(7) == 0;
    }
    return var_s0;
}
