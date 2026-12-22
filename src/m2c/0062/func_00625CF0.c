#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004154B0();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B7D18;

void func_00625CF0(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006B7D18;
    func_004154B0((u8 *)arg0 + 8);
    func_0041A3B0(var_s0);
    return;
}
