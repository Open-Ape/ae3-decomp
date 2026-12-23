#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378190();
M2C_UNK func_00378D08();
M2C_UNK func_0041A3B0();
extern M2C_UNK *VSnow_vtable;

void VSnow_delete(M2C_UNK *arg0) {
    M2C_UNK *var_s0;

    var_s0 = arg0;
    *var_s0 = &VSnow_vtable;
    func_00378D08((u8 *)arg0 + 0x44);
    func_00378190(var_s0);
    func_0041A3B0(var_s0);
    return;
}
