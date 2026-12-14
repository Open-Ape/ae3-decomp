#include "common.h"
#include "m2c_macros.h"
int func_001DD010();
s32 func_001DC578(s32 arg0, void *arg1, s32 arg2) {
    s32 temp_a2;
    s32 var_v0;

    temp_a2 = arg2 & 0xFF;
    if (temp_a2 != 0) {
        if (M2C_FIELD(arg1, s32 *, 8) >= 0) {
            do {
                func_001DD010(arg0);
            } while (M2C_FIELD(arg1, s32 *, 8) >= 0);
        }
        var_v0 = 1;
    } else {
        func_001DD010(arg0);
        var_v0 = 0;
        if (M2C_FIELD(arg1, s32 *, 8) < 0) var_v0 = 1;
    }
    return var_v0;
}
