#include "common.h"
#include "m2c_macros.h"

s32 func_0028F1F8(void *arg0) {
    s32 var_v0;

    var_v0 = 1;
    if ((M2C_FIELD(M2C_FIELD(arg0, void **, 0), f32 *, 0x20) * M2C_FIELD(arg0, f32 *, 8)) <= M2C_FIELD(arg0, f32 *, 0x10)) {
        goto block_2;
    }
    var_v0 = 0;
block_2:
    return var_v0;
}
