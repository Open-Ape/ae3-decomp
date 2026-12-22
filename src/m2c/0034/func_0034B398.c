#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */

s32 func_0034B398(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(arg0, s32 *, 0x80) != 0) {
        if (M2C_FIELD(arg0, f32 *, 0x68) < M2C_FIELD(arg0, f32 *, 0x84)) {
            var_v0 = 1;
        }
    }
    return var_v0;
}
