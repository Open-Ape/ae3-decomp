#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00256CF8();                  /* extern */
M2C_UNK func_0038C7A0();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
void func_002580AC();                     /* static */
extern M2C_UNK D_006AF3D0;

void func_00257D5C(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &D_006AF3D0;
    var_s0 = arg0;
    func_002580AC(arg0);
    func_0038C7A0((u8 *)var_s0 + 0x30);
    func_00256CF8(var_s0);
    func_0041A3B0(var_s0);
    return;
}
