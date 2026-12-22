#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */

s32 func_0049EBF4(void *arg0) {
    f32 *temp_t7;
    f32 temp_f1;
    f32 var_f0;
    s32 var_v0;

    temp_t7 = M2C_FIELD(arg0, f32 **, 0x38);
    var_f0 = M2C_FIELD(arg0, f32 *, 0x3C);
    temp_f1 = *temp_t7;
    var_v0 = 0;
    if (!(temp_f1 < var_f0)) {
        var_f0 = M2C_FIELD(arg0, f32 *, 0x40);
        if (var_f0 < temp_f1) {
            goto block_2;
        }
    } else {
block_2:
        *temp_t7 = var_f0;
        var_v0 = 1;
    }
    return var_v0 & 0xFF;
}
