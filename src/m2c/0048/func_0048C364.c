#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8();                  /* extern */
M2C_UNK func_0023F9A0();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A54E8;

void func_0048C364(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006A54E8;
    func_0023F9A0((u8 *)arg0 + 0x198);
    func_00103CE8(var_s0);
    func_0041A3B0(var_s0);
    return;
}
