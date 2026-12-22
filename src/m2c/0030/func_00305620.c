#include "common.h"
#include "m2c_macros.h"

void func_00305620(s32 arg0) {
    s32 var_t6;

    var_t6 = 0;
    do {
        M2C_FIELD((arg0 + var_t6), s8 *, 4) = 0;
        var_t6 += 1;
    } while (var_t6 < 5);
}
