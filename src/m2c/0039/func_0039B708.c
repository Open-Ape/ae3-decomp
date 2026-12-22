#include "common.h"
#include "m2c_macros.h"

s32 func_001651E4();                          /* extern */
M2C_UNK func_0016525C();             /* extern */

void func_0039B708(void *arg0) {
    void *var_s0;
    void *var_s1;

    var_s0 = arg0 + 0x60;
    var_s1 = arg0;
    if (func_001651E4(var_s0) == 0) {
        goto block_2;
    }
    func_0016525C(var_s0, 3);
    M2C_FIELD(var_s1, s32 *, 0x68) = -1;
    M2C_FIELD(var_s1, s32 *, 0x6C) = -1;
block_2:
    return;
}
