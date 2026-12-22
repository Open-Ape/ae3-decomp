#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK *D_00649DB0;

s32 func_0027A568(void) {
    M2C_UNK *temp_t7;
    s32 var_v0;

    temp_t7 = *D_00649DB0;
    var_v0 = 0;
    if (temp_t7 != NULL) {
#ifdef VERSION_SCPS_15096
        var_v0 = M2C_FIELD(temp_t7, s32 *, 8) == 3;
#else
        var_v0 = M2C_FIELD(temp_t7, s32 *, 8) == 7;
#endif
    }
    return var_v0 & 0xFF;
}
