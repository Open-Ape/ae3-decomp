#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B3B8();                      /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
extern M2C_UNK *D_006A2E98;
extern M2C_UNK *D_006B3CE0;

void func_005859A0(M2C_UNK *arg0) {
    M2C_UNK *var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006B3CE0;
    func_0020B3B8((u8 *)arg0 + 0x58);
    *var_s0 = &D_006A2E98;
    func_0041A3B0(var_s0);
    return;
}
