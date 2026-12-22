#include "common.h"
#include "m2c_macros.h"

void func_00442060(s32 arg0) {
    M2C_UNK (***temp_t7_2)(M2C_UNK);
    s32 var_s0;
    s32 var_s1;
    void *temp_t7;

    var_s0 = 0;
    var_s1 = arg0;
loop_1:
    temp_t7 = (u8 *)var_s1 + (var_s0 * 4);
    var_s0 += 1;
    {
        void (***o)(void *) = M2C_FIELD(temp_t7, void (****)(void *), 4);
        if (o == NULL) {
            goto block_3;
        }
        (**o)(o);
    }
block_3:
    if (var_s0 < 0x10) {
        goto loop_1;
    }
    return;
}
