#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8();                  /* extern */
M2C_UNK func_0010C83C();                      /* extern */
M2C_UNK func_0010D608();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A32C0;
extern M2C_UNK D_006A34F0;

void func_0044C4D0(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006A32C0;
    func_0010D608((u8 *)arg0 + 0x270);
    M2C_FIELD(var_s0, M2C_UNK **, 0x218) = &D_006A34F0;
    func_0010C83C((u8 *)var_s0 + 0x218);
    func_00103CE8(var_s0);
    func_0041A3B0(var_s0);
    return;
}
