#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378190();
M2C_UNK func_00378D08();
M2C_UNK func_0041A3B0();
extern void *VBrokenState_vtable;

void VBrokenState_delete(void ***arg0) {
    void ***var_s0;

    var_s0 = arg0;
    *var_s0 = &VBrokenState_vtable;
    func_00378D08((u8 *)arg0 + 0x48);
    func_00378190(var_s0);
    func_0041A3B0(var_s0);
    return;
}
