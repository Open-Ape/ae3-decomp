#include "common.h"
#include "m2c_macros.h"

extern void *D_00649DB0;

f32 func_0027A688(void) {
    f32 var_f0;

    var_f0 = 0.0f;
    if (D_00649DB0 != NULL) {
        var_f0 = M2C_FIELD(D_00649DB0, f32 *, 0xC);
    }
    return var_f0;
}
