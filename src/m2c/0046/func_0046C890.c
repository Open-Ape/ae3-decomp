#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00203244();                   /* extern */

void func_0046C890(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    if (M2C_FIELD(var_s0, u8 *, 0x12B) == 0) {
        goto block_2;
    }
    func_00203244(NULL);
    M2C_FIELD(var_s0, s32 *, 0x124) = 0;
    M2C_FIELD(var_s0, s8 *, 0x128) = 1;
    M2C_FIELD(var_s0, u8 *, 0x12B) = 0U;
block_2:
    return;
}
