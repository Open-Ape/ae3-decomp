#include "common.h"
#include "m2c_macros.h"

void *func_00344D90(void *);
f32 func_00344DC4(void *);
s32 func_0033CD88(void *, M2C_UNK);                 /* extern */
s32 func_003439A0(void *, M2C_UNK);                 /* extern */
s32 func_00344E14(void *);                          /* extern */

s32 func_005A9040(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    if (func_00344E14(temp_s0) != 0) {
        return func_0033CD88(temp_s0, 8);
    }
    if ((func_00344DC4(temp_s0) >= 30.0f) && (func_003439A0(temp_s0, 2) != 0)) {
        M2C_FIELD(M2C_FIELD(M2C_FIELD(func_00344D90(temp_s0), void **, 8), void **, 0x148), f32 *, 0x34) = 2.0f;
    }
    return 0;
}
