#include "common.h"
#include "m2c_macros.h"

void func_00109514(void *arg0) {
    s32 var_s0;
    void *temp_a0;

    var_s0 = 0;
    if (M2C_FIELD(arg0, s32 *, 0x0) > 0) {
        do {
            temp_a0 = arg0 + (var_s0 * 0x90);
            var_s0 += 1;
            func_001096C4(temp_a0 + 0x10);
        } while (var_s0 < M2C_FIELD(arg0, s32 *, 0x0));
    }
    M2C_FIELD(arg0, s32 *, 0x0) = 0;
}
