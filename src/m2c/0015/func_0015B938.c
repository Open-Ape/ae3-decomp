#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015BD88(void *);                      /* extern */
M2C_UNK func_0015BF58(void *, s32);                 /* extern */

void func_0015B938(void *arg0) {
    s32 var_s1;
    s32 var_s1_2;
    void *var_s0;
    void *var_s0_2;

    var_s0 = arg0;
    var_s1 = 2;
    do {
        var_s1 -= 1;
        func_0015BD88(var_s0);
        var_s0 += 4;
    } while (var_s1 != -1);
    var_s1_2 = 0;
    var_s0_2 = arg0;
    do {
        func_0015BF58(var_s0_2, var_s1_2);
        var_s1_2 += 1;
        var_s0_2 += 4;
    } while (var_s1_2 < 3);
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
}
