#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0026F364();                      /* extern */
extern M2C_UNK D_00649730;

void func_0026F184(void) {
    s32 var_s0;
    void *temp_a0;

    var_s0 = 0;
loop_1:
    temp_a0 = (u8 *)&D_00649730 + var_s0 * 0xF0;
    var_s0 += 1;
    func_0026F364(temp_a0);
    if (var_s0 < 2) {
        goto loop_1;
    }
    return;
}
