#include "common.h"
#include "m2c_macros.h"

f32 fabsf(f32);

f32 func_00331D18(f32, f32);                        /* extern */

f32 func_00331E8C(void *arg0, f32 fparg0, f32 fparg1) {
    f32 var_f1;

    var_f1 = 1.0f;
    if (fparg1 != 0.0f) {
        var_f1 = fabsf(func_00331D18(M2C_FIELD(arg0, f32 *, 0x10), fparg0)) / fparg1;
    }
    return var_f1;
}
