#include "common.h"
#include "m2c_macros.h"

s8 func_0038E4BC();           /* extern */

void func_002B450C(void *arg0, const char *arg1) {
    s8 temp_v0;
    void *var_s0;

    var_s0 = arg0;
    if (M2C_FIELD(arg0, u8 *, 0x1C) == 0) {
        goto block_3;
    }
    temp_v0 = func_0038E4BC(arg0, arg1);
    if (temp_v0 < 0) {
        goto block_3;
    }
    M2C_FIELD(var_s0, s64 *, 0x40) = (s64) (M2C_FIELD(var_s0, s64 *, 0x40) & ~((s64) 1 << temp_v0));
block_3:
    return;
}
