#include "common.h"

void func_001DF154(s32 *arg0, s32 arg1) {
    s32 temp_t3;
    s32 var_a1;
    s32 var_t4;

    var_t4 = 0;
    var_a1 = (arg1 * 8) & 0xFF;
    temp_t3 = var_a1;
    do {
        arg0[var_a1] = (var_t4 << 0x1D) + 0xFFFFFF;
        var_a1 = (var_a1 + 1) & 0xFF;
        var_t4 = (var_t4 + 1) & 0xFF;
    } while (var_a1 < (temp_t3 + 8));
}
