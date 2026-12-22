#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0016142C();                         /* extern */
extern M2C_UNK D_006A5E40;

void func_00161F3C(M2C_UNK **arg0, void *arg1, s32 arg2) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    func_001605B0(arg0, arg1, arg2);
    *var_s0 = &D_006A5E40;
    func_0016142C((u8 *)var_s0 + 0x50);
    return;
}
