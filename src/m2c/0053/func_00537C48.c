#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038D4FC();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */

void func_00537C48(M2C_UNK ***arg0) {
    M2C_UNK ***var_s1;
    M2C_UNK **var_s0;
    s32 var_s2;

    var_s1 = arg0;
    var_s2 = 0xF;
loop_1:
    func_0038D4FC(*var_s1);
    var_s0 = *var_s1;
    var_s1 += 1;
    if (var_s0 == NULL) {
        goto block_3;
    }
    func_0038D4FC(var_s0);
    func_0041A3B0(var_s0);
block_3:
    var_s2 -= 1;

    if (var_s2 >= 0) {
        goto loop_1;
    }
    return;
}
