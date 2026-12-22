#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00323730();                   /* extern */
M2C_UNK func_00352A28();                      /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
void func_00584E50();                     /* static */
extern M2C_UNK D_006B1D68;
extern M2C_UNK D_006B3D70;

void func_00583680(M2C_UNK *arg0) {
    M2C_UNK *var_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1D68;
    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0x48) = &D_006B3D70;
    func_00352A28((u8 *)arg0 + 0x48);
    func_00584E50((u8 *)var_s0 + 0x30);
    func_00323730(var_s0);
    func_0041A3B0(var_s0);
    return;
}
