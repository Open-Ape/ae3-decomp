#include "common.h"
#include "m2c_macros.h"

f32 func_0023CAE8();                    /* extern */

f32 func_0037F008(void ****arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(**arg0, s32 *, 0xFC);
    if (temp_t7 != 0) {
        return func_0023CAE8(temp_t7, 0);
    }
    return 0.0f;
}
