#include "common.h"
#include "m2c_macros.h"
void func_00164070();

void func_00164E94(s32 **arg0) {
    s32 temp_t7;
    s32 temp_t7_2;
    s32 var_s0;

    var_s0 = 0;
    do {
        temp_t7 = var_s0 * 8;
        var_s0 += 1;
        temp_t7_2 = *(s32 *)(temp_t7 + **arg0);
        if (temp_t7_2 != 0) {
            func_00164070(temp_t7_2);
        }
    } while (var_s0 < 0x80);
}
