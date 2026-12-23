#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00246604(s32);

void boss_Goliac2_doPreDraw(s32 arg0) {
    s32 var_s0;
    s32 var_s1;

    var_s0 = arg0 + 0x170;
    var_s1 = 2;
    do {
        var_s1 -= 1;
        func_00246604(var_s0);
        var_s0 += 0x40;
    } while (var_s1 >= 0);
}
