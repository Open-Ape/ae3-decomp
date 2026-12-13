#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

void func_004B4DD0(s128 *arg0) {
    s128 *var_a0;
    s128 temp_t7;
    s32 var_t6;

    var_a0 = arg0;
    var_t6 = 2;
    do {
        var_t6 -= 1;
        temp_t7 = m2c_ee_ppacw_bits(0, 0);
        *var_a0 = m2c_ee_ppacw(temp_t7, temp_t7);
        var_a0 += 1;
    } while (var_t6 != -1);
}
