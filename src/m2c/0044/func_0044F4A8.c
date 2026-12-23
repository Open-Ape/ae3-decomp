#include "common.h"
#include "m2c_macros.h"

extern void (*D_006A3568)(void);
extern M2C_UNK D_006BA018;
extern M2C_UNK D_006BA250;
extern M2C_UNK D_006BA258;

M2C_UNK *func_0044F4A8(void *arg0) {
    M2C_UNK *var_v0;
    s32 temp_t6;

    temp_t6 = M2C_FIELD(arg0, s32 *, 0x34);
    var_v0 = &D_006BA250;
    if (temp_t6 != 0) {
        var_v0 = &D_006BA258;
        if (temp_t6 != 1) {
            var_v0 = &D_006BA018;
        }
    }
    return var_v0;
}
