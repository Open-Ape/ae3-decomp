#include "common.h"
#include "m2c_macros.h"

s32 func_0026ABD0(void **arg0) {
    s32 var_v0;
    void *temp_t7;

    temp_t7 = M2C_FIELD(*arg0, void **, 0x44);
    var_v0 = 0;
    if (temp_t7 != NULL) {
        var_v0 = ((s32) (M2C_FIELD(temp_t7, s32 *, 4) - M2C_FIELD(temp_t7, s32 *, 0)) >> 6) != 0;
    }
    return var_v0 & 0xFF;
}
