#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036C1F8();                            /* extern */
extern M2C_UNK D_006ADAE0;

void func_004D9FC8(void *arg0) {
    s32 var_t5;
    void *var_s0;
    void *var_t6;

    var_s0 = arg0;
    func_0036C1F8(arg0);
    var_t6 = var_s0 + 0x10;
    var_t5 = 0x1F;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006ADAE0;
    do {
        M2C_FIELD(var_t6, s8 *, 0x10) = 0;
        M2C_FIELD(var_t6, s128 *, 0) = (s128) M2C_ERROR(/* unknown instruction: por $t7, $zero, $zero */);
        var_t5 -= 1;
        M2C_FIELD(var_t6, s32 *, 0x14) = 0;
        M2C_FIELD(var_t6, s32 *, 0x18) = 0;
        var_t6 += 0x20;
    } while (var_t5 != -1);
    M2C_FIELD(var_s0, s32 *, 0x410) = 0;
    M2C_FIELD(var_s0, s32 *, 0x414) = 0;
}
