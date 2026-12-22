#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00323730();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
void func_0058EC04();                     /* static */
extern M2C_UNK D_006B2278;

void func_0058DFE0(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006B2278;
    func_0058EC04((u8 *)arg0 + 0x30);
    func_00323730(var_s0);
    func_0041A3B0(var_s0);
    return;
}
