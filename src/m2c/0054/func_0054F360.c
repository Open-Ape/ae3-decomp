#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002767F4();                   /* extern */
s32 func_00276B68(void *, s32, s32, s32, f32); /* extern */
M2C_UNK func_00277118(void *, s32, f32);     /* extern */
f32 func_002773D4();     /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */

f32 func_0054F360(void *arg0, s32 arg1, f32 fparg0) {
    M2C_UNK *var_s0;
    f32 var_f20;
    f32 var_f21;
    f32 var_f22;
    void *var_s1;

    var_f21 = fparg0;
    var_f22 = 0.0f;
    var_s1 = arg0;
    var_s0 = M2C_FIELD(arg0, M2C_UNK **, 0x80);
    if (func_00276B68(var_s0, arg1, 0, 0, 0.0f) != 0) {
        func_002767F4(var_s0);
    }
    var_f20 = func_002773D4(var_s0, 0, 0);
    if (var_f21 != 1.0f) {
        func_00277118(M2C_FIELD(var_s1, M2C_UNK **, 0x80), 0, var_f21);
        if (var_f21 == 0.0f) {
            var_f20 = 0.0f;
        } else {
            var_f20 /= var_f21;
        }
    }
    return var_f20;
}
