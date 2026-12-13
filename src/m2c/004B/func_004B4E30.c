#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

void func_004B4E30(void *arg0) {
    s128 *var_t6;
    s128 temp_t7;
    s32 var_t5;

    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    var_t5 = 2;
    var_t6 = arg0 + 0x20;
    do {
        var_t5 -= 1;
        temp_t7 = m2c_ee_ppacw_bits(0, 0);
        *var_t6 = m2c_ee_ppacw(temp_t7, temp_t7);
        var_t6 += 1;
    } while (var_t5 != -1);
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
}
