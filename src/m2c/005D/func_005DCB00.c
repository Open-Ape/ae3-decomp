#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B5100;

void func_005DCB00(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006B5100;
    func_005DC8FC((u8 *)arg0 + 0x5c);
    *var_s0 = &D_006A2E98;
    return;
}
