#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AF970;

void func_0028E66C(void *arg0) {
    s32 var_t6;
    void *temp_t7;

    var_t6 = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AF970;
loop_1:
    temp_t7 = arg0 + (var_t6 * 4);
    var_t6 += 1;
    M2C_FIELD(temp_t7, s32 *, 4) = 0;
    if (var_t6 < 0x20) {
        goto loop_1;
    }
    M2C_FIELD(arg0, s32 *, 0x504) = 0;
    return;
}
