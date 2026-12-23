#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378190();
M2C_UNK func_0041A3B0(M2C_UNK **);
extern M2C_UNK VWaitingForTouchState_006B5750_vtable;

void VWaitingForTouchState_006B5750_delete(M2C_UNK **arg0) {
    *arg0 = &VWaitingForTouchState_006B5750_vtable;
    func_00378190(arg0);
    func_0041A3B0(arg0);
}
