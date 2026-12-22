#include "common.h"
#include "m2c_macros.h"

void func_0025B7EC(s32 arg0, s32 arg1) {
    void **temp_t7;
    void *var_s0;

    var_s0 = M2C_FIELD(((arg1 * 0x10) + arg0), void **, 8);
loop_1:
    if (var_s0 != NULL) {
        temp_t7 = M2C_FIELD(var_s0, void ***, 0xC);
        var_s0 = M2C_FIELD(var_s0, void **, 4);
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
            goto loop_1;
        }
    }
}
