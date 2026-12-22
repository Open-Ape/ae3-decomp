#include "common.h"
#include "m2c_macros.h"

s32 func_0021B788(s32, f32);              /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */

s32 func_00186418(void *arg0) {
    s32 temp_t7;
    s32 var_v0;

    var_v0 = 0;
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x140);
    if (temp_t7 != 0) {
        var_v0 = func_0021B788(temp_t7, 0) & 0xFF;
    }
    return var_v0;
}
