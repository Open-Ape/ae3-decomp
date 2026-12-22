#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_005DC8FC();                      /* extern */
extern M2C_UNK *D_006A2E98;
extern M2C_UNK *D_006B5100;

void func_005DCB40(M2C_UNK *arg0) {
    M2C_UNK *var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006B5100;
    func_005DC8FC((u8 *)arg0 + 0x5C);
    *var_s0 = &D_006A2E98;
    func_0041A3B0(var_s0);
    return;
}
