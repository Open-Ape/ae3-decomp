#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378190();
M2C_UNK func_0041A3B0();
extern M2C_UNK VMove_vtable;

void VMove_delete(M2C_UNK **arg0) {
    *arg0 = &VMove_vtable;
    func_00378190(arg0);
    func_0041A3B0(arg0);
}
