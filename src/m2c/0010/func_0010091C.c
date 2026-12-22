#include "common.h"
#include "m2c_macros.h"

s32 func_0010091C(void *arg0, char *arg1) {
    s32 var_a0;
    void *temp_v0;

    temp_v0 = func_0010070C(arg0, arg1);
    var_a0 = -1;
    if (temp_v0 == NULL) {
        goto block_2;
    }
    var_a0 = temp_v0 - (arg0 + M2C_FIELD(arg0, s32 *, 0x14));
block_2:
    return var_a0;
}
