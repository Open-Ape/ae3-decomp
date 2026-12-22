#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF33C();                   /* extern */
M2C_UNK func_001F2580();                      /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
extern M2C_UNK D_006B3FB0;

void func_005B9788(M2C_UNK *arg0) {
    M2C_UNK *var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006B3FB0;
    func_001F2580((u8 *)arg0 + 0x18);
    func_001EF33C(var_s0);
    func_0041A3B0(var_s0);
    return;
}
