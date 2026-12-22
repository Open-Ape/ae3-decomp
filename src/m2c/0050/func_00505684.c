#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001C0C08();                      /* extern */
extern M2C_UNK D_006AED30;
extern M2C_UNK D_006AF010;

void func_00505684(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006AED30;
    func_001C0C08(arg0 + 3);
    *var_s0 = &D_006AF010;
    return;
}
