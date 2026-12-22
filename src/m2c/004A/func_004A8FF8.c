#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00183574();                      /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A7AA8;

void func_004A8FF8(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006A7AA8;
    func_00183574((u8 *)arg0 + 0x60);
    *var_s0 = &D_006A2E98;
    return;
}
