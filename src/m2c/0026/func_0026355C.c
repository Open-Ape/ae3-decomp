#include "common.h"
#include "m2c_macros.h"

void *func_0026345C();                              /* extern */

s32 func_0026355C(s32 arg0, s32 arg1, void *arg2) {
    s32 var_t4;
    void *temp_t5;
    void *temp_t6;
    void *temp_v0;

    temp_v0 = func_0026345C(arg0, arg1);
    temp_t6 = M2C_FIELD(temp_v0, void **, 0x28);
    var_t4 = 0;
    temp_t5 = temp_t6 - 0x40;
    if (M2C_FIELD(temp_v0, s32 *, 0x24) != temp_t6) {
        var_t4 = 1;
        M2C_FIELD(arg2, s128 *, 0) = (s128) M2C_FIELD(temp_t6, s128 *, -0x40);
        M2C_FIELD(arg2, s128 *, 0x10) = (s128) M2C_FIELD(temp_t5, s128 *, 0x10);
        M2C_FIELD(arg2, s128 *, 0x20) = (s128) M2C_FIELD(temp_t5, s128 *, 0x20);
        M2C_FIELD(arg2, s128 *, 0x30) = (s128) M2C_FIELD(temp_t5, s128 *, 0x30);
    }
    return var_t4;
}
