#include "common.h"
#include "m2c_macros.h"

void func_0021B254(void *arg0, s32 arg1) {
    s32 var_t5;
    void *var_t6;

    M2C_FIELD(arg0, s32 *, 0) = arg1;
    var_t6 = arg0;
    var_t5 = 2;
    do {
        M2C_FIELD(var_t6, s32 *, 4) = 0;
        var_t5 -= 1;
        M2C_FIELD(var_t6, s32 *, 0x10) = 0;
        var_t6 += 4;
    } while (var_t5 >= 0);
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (arg1 + 0x18);
}
