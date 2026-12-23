#include "common.h"
#include "m2c_macros.h"

s32 func_0033CD88();
s32 func_00344E14();
extern void *D_00697174;

s32 func_00592120(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    if (D_00697174 == NULL) {
        goto block_4;
    }
    if (func_00344E14(temp_s0) != 0) {
        goto block_3;
    }
    return 0;
block_3:
block_4:
    return func_0033CD88(temp_s0, 8);
}
