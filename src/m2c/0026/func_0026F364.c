#include "common.h"

void func_0026F3B4(s32 arg0);                       /* static */

void func_0026F364(void *arg0) {
    s32 temp_a0;
    s32 var_s0;

    var_s0 = 0;
    do {
        temp_a0 = arg0 + (var_s0 * 0x70);
        var_s0 += 1;
        func_0026F3B4(temp_a0 + 0x10);
    } while (var_s0 < 2);
}
