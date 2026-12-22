#include "common.h"
#include "m2c_macros.h"

void func_0049F8EC(void *arg0, s32 arg1) {
    s32 var_t6;
    void *var_a0;

    var_a0 = arg0;
    var_t6 = 0x4F;
    do {
        if (M2C_FIELD(var_a0, s32 *, 0x124) == arg1) {
            M2C_FIELD(var_a0, s32 *, 0x124) = 0;
        }
        var_t6 -= 1;
        var_a0 += 4;
    } while (var_t6 >= 0);
}
