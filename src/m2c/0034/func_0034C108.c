#include "common.h"
#include "m2c_macros.h"

void func_0034C108(void *arg0, s32 arg1) {
    s32 temp_t6;
    s32 var_t5;
    void **var_a0;

    var_t5 = 0;
    temp_t6 = M2C_FIELD(arg0, s32 *, 8);
    if (temp_t6 > 0) {
        var_a0 = M2C_FIELD(arg0, void ***, 4);
        do {
            var_t5 += 1;
            M2C_FIELD(*var_a0, s32 *, 0x7C) = arg1;
            var_a0++;
        } while (var_t5 < temp_t6);
    }
}
