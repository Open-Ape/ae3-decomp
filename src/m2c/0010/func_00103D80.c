#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103DD8();
M2C_UNK func_0010DB08();
M2C_UNK func_0010DEAC();
M2C_UNK func_0041A3B0();
extern M2C_UNK D_006A2E50;
extern M2C_UNK D_006A2E98;

void func_00103D80(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &D_006A2E50;
    var_s0 = arg0;
    func_00103DD8(arg0);
    func_0010DB08(var_s0);
    func_0010DEAC((u8 *)var_s0 + 0x94);
    *var_s0 = &D_006A2E98;
    func_0041A3B0(var_s0);
    return;
}
