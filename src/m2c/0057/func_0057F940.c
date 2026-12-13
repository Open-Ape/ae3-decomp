#include "common.h"
#include "m2c_macros.h"

f32 func_003318A0(void *, f32);                     /* extern */

s32 func_0057F940(void *arg0) {
    f32 temp_f0;
    s32 var_v0;
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 8);
    temp_f0 = func_003318A0(temp_a0 + 0x430, M2C_FIELD(temp_a0, f32 *, 0x430));
    var_v0 = 0;
    if ((temp_f0 > 0.0f) && (temp_f0 < 1.0f)) {
        var_v0 = 1;
    }
    return var_v0 & 0xFF;
}
