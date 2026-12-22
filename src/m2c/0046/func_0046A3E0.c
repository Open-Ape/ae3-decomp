#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8();                  /* extern */
M2C_UNK func_0010D608();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A4670;

void func_0046A3E0(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006A4670;
    func_0010D608((u8 *)arg0 + 0x1D0);
    func_0010D608((u8 *)var_s0 + 0x150);
    func_00103CE8(var_s0);
    func_0041A3B0(var_s0);
    return;
}
