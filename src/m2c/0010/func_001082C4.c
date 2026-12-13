#include "common.h"
#include "m2c_macros.h"

void *func_00108280();                              /* extern */

f32 func_001082C4(void) {
    f32 var_f0;
    void *temp_v0;

    temp_v0 = func_00108280();
    var_f0 = -1.0f;
    if (temp_v0 != NULL) {
        var_f0 = M2C_FIELD(temp_v0, f32 *, 4);
    }
    return var_f0;
}
