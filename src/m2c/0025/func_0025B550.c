#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AF410;

void func_0025B550(void *arg0) {
    s32 var_t4;
    void *var_t5;

    M2C_FIELD(arg0, s128 *, 0x220) = (s128) M2C_ERROR(/* unknown instruction: por $t7, $zero, $zero */);
    var_t5 = arg0;
    var_t4 = 0x20;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AF410;
    do {
        M2C_FIELD(var_t5, s32 *, 0x10) = 0;
        M2C_FIELD(var_t5, void **, 4) = (void *) (var_t5 - 0xC);
        M2C_FIELD(var_t5, void **, 8) = (void *) (var_t5 + 0x14);
        var_t4 -= 1;
        var_t5 += 0x10;
    } while (var_t4 >= 0);
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0x208) = 0;
    M2C_FIELD(arg0, s32 *, 0x230) = 0;
    M2C_FIELD(arg0, s32 *, 0x234) = 0;
}
