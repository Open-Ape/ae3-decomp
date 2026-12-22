#include "common.h"
#include "m2c_macros.h"

s32 *func_0041B8B0();                        /* extern */

void func_0049E988(void **arg0) {
    s32 *temp_v0;
    s32 var_t5;
    void *temp_t4;
    void *var_t6;

    temp_v0 = func_0041B8B0(0x404);
    temp_t4 = (s8 *)temp_v0 + 4;
    *temp_v0 = 0x80;
    var_t6 = temp_t4;
    var_t5 = 0x7F;
    do {
        M2C_FIELD(var_t6, s32 *, 0) = 0;
        var_t5 -= 1;
        M2C_FIELD(var_t6, s16 *, 4) = 0;
        var_t6 += 8;
    } while (var_t5 != -1);
    *arg0 = temp_t4;
}
