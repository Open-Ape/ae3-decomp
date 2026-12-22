#include "common.h"
#include "m2c_macros.h"

void *func_0025DC98(s32, s32, void *);

void *func_0025DEA4(s32 arg0, s32 arg1, void *key) {
    void *temp_v0;
    s32 var_s0;
    s32 var_s1;

    var_s0 = arg1;
    var_s1 = arg0;
    temp_v0 = func_0025DC98(arg0, arg1, key);
    if (temp_v0 == 0) {
        goto block_2;
    }
    M2C_FIELD((u8 *)var_s1 + (var_s0 << 2), void **, 0x88) = temp_v0;
block_2:
    return temp_v0;
}
