#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00256CF8();                  /* extern */
M2C_UNK func_0038C18C();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
void func_002578F0();                     /* static */
extern M2C_UNK D_006AF3E0;

void func_0025748C(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &D_006AF3E0;
    var_s0 = arg0;
    func_002578F0(arg0);
    func_0038C18C((u8 *)var_s0 + 0x30);
    func_00256CF8(var_s0);
    func_0041A3B0(var_s0);
    return;
}
