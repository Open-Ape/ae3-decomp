#include "common.h"
#include "m2c_macros.h"

void *func_003B9C20(void *arg0) {
    void *var_v0;

    var_v0 = NULL;
    if (M2C_FIELD(arg0, u16 *, 0xE) != 0) {
        var_v0 = arg0 + M2C_FIELD(arg0, u16 *, 0xC) + M2C_FIELD(arg0, s32 *, 8);
    }
    return var_v0;
}
