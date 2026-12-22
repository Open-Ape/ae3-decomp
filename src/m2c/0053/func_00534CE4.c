#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002B4490();                  /* extern */
void func_00532EE8();                     /* static */
void func_00532F50();           /* static */

void func_00534CE4(void *arg0) {
    s32 var_s2;
    void *temp_s0;
    void *temp_s0_2;

    if (M2C_FIELD(arg0, u8 *, 0xB0) == 0) {
        goto block_4;
    }
    var_s2 = 0;
    func_002B4490(arg0 + 0xB8);
    func_002B4490(arg0 + 0x118);
    func_002B4490(arg0 + 0x178);
loop_2:
    temp_s0 = arg0 + (var_s2 * 0x50);
    var_s2 += 1;
    temp_s0_2 = temp_s0 + 0x10;
    func_00532F50(temp_s0_2, 1);
    func_00532EE8(temp_s0_2);
    if (var_s2 < 2) {
        goto loop_2;
    }
    M2C_FIELD(arg0, u8 *, 0xB0) = 0U;
block_4:
    return;
}
