#include "common.h"
#include "m2c_macros.h"

s32 func_0020BAE8();                                /* extern */
M2C_UNK func_0020BC3C(s32, M2C_UNK, f32);           /* extern */

void func_0020BD78(void *arg0, s32 arg1, f32 fparg0) {
    s32 temp_v0;

    temp_v0 = func_0020BAE8(arg0);
    if (temp_v0 != 0) {
        func_0020BC3C(temp_v0, 0, fparg0);
    }
}
