#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003766DC();                      /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B4F30;

void func_005D9AE0(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006B4F30;
    func_003766DC((u8 *)arg0 + 0xA0);
    *var_s0 = &D_006A2E98;
    return;
}
