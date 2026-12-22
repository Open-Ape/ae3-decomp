#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */

void func_0017E988(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    f32 temp_f0;
    f32 var_f0;

    M2C_FIELD(arg0, f32 *, 0x38) = 0.0f;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    var_f0 = M2C_FIELD(arg0, f32 *, 0x38);
    M2C_FIELD(arg0, f32 *, 0x48) = fparg2;
    M2C_FIELD(arg0, f32 *, 0x3C) = fparg0;
    M2C_FIELD(arg0, f32 *, 0x40) = fparg1;
    if (fparg2 != var_f0) {
        temp_f0 = fparg0 / fparg2;
        var_f0 = temp_f0 * temp_f0;
    }
    M2C_FIELD(arg0, f32 *, 0x60) = var_f0;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0;
}
