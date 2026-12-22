#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF33C();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_006271F8();                  /* extern */
extern M2C_UNK D_006AD780;

void func_001F0D10(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006AD780;
    func_006271F8((u8 *)arg0 + 0x14);
    func_001EF33C(var_s0);
    func_0041A3B0(var_s0);
    return;
}
