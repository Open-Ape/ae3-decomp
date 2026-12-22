#include "common.h"
#include "m2c_macros.h"

f32 func_003B9CB0(void *, f32);                             /* extern */

f32 func_003B9D38(void *arg0, f32 argf0) {
    s32 temp_t6;

    temp_t6 = *M2C_FIELD(arg0, s32 **, 8);
    if (temp_t6 != 0) {
        return func_003B9CB0(temp_t6, argf0);
    }
    return *M2C_FIELD(arg0, f32 **, 0);
}
