#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00323730();                   /* extern */
M2C_UNK func_00352A6C();                      /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
M2C_UNK func_00580FC4();                      /* extern */
extern M2C_UNK *D_006B2020;

void func_00588C54(M2C_UNK *arg0) {
    M2C_UNK *var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, void **, 0) = &D_006B2020;
    func_00352A6C((u8 *)arg0 + 0x34);
    func_00580FC4((u8 *)var_s0 + 0x30);
    func_00323730(var_s0);
    func_0041A3B0(var_s0);
    return;
}
