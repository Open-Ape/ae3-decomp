#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800();                    /* extern */
M2C_UNK func_0050BC68();          /* extern */
M2C_UNK func_0050C014(); /* extern */

void func_00253020(M2C_UNK **arg0) {
    M2C_UNK **var_s1;
    M2C_UNK *temp_v0;
    M2C_UNK *var_s0;

    var_s1 = arg0;
    temp_v0 = func_0041B800(0x34);
    var_s0 = temp_v0;
    func_0050BC68(temp_v0, 0x200);
    func_0050C014((u8 *)var_s0 + 0x24, 0x40, 0);
    *var_s1 = var_s0;
    return;
}
