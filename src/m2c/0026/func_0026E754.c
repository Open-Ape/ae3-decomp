#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                   /* extern */
M2C_UNK func_0051750C();                   /* extern */
M2C_UNK func_00517568();                         /* extern */
M2C_UNK func_005175BC(); /* extern */

void func_0026E754(u8 **arg0) {
    u8 *var_s0;

    var_s0 = *arg0;
    if (var_s0 == NULL) {
        goto block_3;
    }
    func_00517568(var_s0 + 0x48);
    func_00517568(var_s0 + 0x3C);
    func_00517568(var_s0 + 0x30);
    func_00517568(var_s0 + 0x24);
    func_00517568(var_s0 + 0x18);
    func_00517568(var_s0 + 0xC);
    func_005175BC(M2C_FIELD(var_s0, M2C_UNK **, 0), M2C_FIELD(var_s0, M2C_UNK **, 4), 0);
    func_0051750C(var_s0);
    func_0041A3B0(var_s0);
    return;
block_3:
    return;
}
