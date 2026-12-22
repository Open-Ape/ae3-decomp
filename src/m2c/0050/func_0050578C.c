#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001C2690();                      /* extern */
extern M2C_UNK D_006AED10;
extern M2C_UNK D_006AF010;

void func_0050578C(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006AED10;
    func_001C2690((u8 *)arg0 + 0xC);
    *var_s0 = &D_006AF010;
    return;
}
