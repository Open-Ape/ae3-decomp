#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_005B3938();               /* extern */
M2C_UNK func_00626C68();                /* extern */
M2C_UNK func_00626C70();                   /* extern */
M2C_UNK func_00626D48();              /* extern */

void func_005B3744(M2C_UNK *****arg0, M2C_UNK *****arg1) {
    u8 sp[0x10];
    M2C_UNK ****temp_a0;
    M2C_UNK ****var_s0;

    temp_a0 = *arg0;
    var_s0 = temp_a0;
    if (temp_a0 != *arg1) {
        do {
            func_00626D48((u8 *)*var_s0 - 0xC, sp);
            func_00626C70(sp);
            func_00626C68(var_s0);
            func_005B3938(arg0);
            var_s0 = *arg0;
        } while (var_s0 != *arg1);
    }
}
