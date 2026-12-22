#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_0064AEF0;
extern s32 D_0064F6F0;

void func_00287480(void) {
    s32 *temp_t6;
    s32 var_t5;

    var_t5 = 0;
loop_1:
    temp_t6 = (s32 *)((u8 *)&D_0064AEF0 + var_t5 * 0x90);
    var_t5 += 1;
    *temp_t6 = 0;
    if (var_t5 < 0x80) {
        goto loop_1;
    }
    D_0064F6F0 = 0;
    return;
}
