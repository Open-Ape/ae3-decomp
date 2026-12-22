#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035DA7C();                            /* extern */
M2C_UNK func_0036B384();                            /* extern */
M2C_UNK func_0036B38C();                            /* extern */
M2C_UNK func_0036B394();                            /* extern */
M2C_UNK func_0036B5F4();                            /* extern */
M2C_UNK func_0036B6F4();                            /* extern */
M2C_UNK func_0036B790();                            /* extern */
M2C_UNK func_0036B854();                            /* extern */
M2C_UNK func_0036B8F0();                            /* extern */
M2C_UNK func_0036B9A0();                            /* extern */

void func_0036BA8C(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x18) + 1;
    M2C_FIELD(arg0, s32 *, 0x18) = temp_t7;
    if (temp_t7 == 1) {
        func_0036B6F4();
    }
    func_0036B38C();
    func_0036B384();
    func_0036B394();
    func_0036B5F4();
    func_0035DA7C();
    func_0036B790();
    func_0036B854();
    func_0036B8F0();
    func_0036BA28();
    func_0036B9A0();
}
