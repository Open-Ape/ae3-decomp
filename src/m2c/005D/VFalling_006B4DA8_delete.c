#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378190();
M2C_UNK func_0041A3B0();
extern M2C_UNK VFalling_006B4DA8_vtable;

void VFalling_006B4DA8_delete(M2C_UNK **arg0) {
    *arg0 = &VFalling_006B4DA8_vtable;
    func_00378190(arg0);
    func_0041A3B0(arg0);
}
