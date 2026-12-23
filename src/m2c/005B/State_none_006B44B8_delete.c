#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378190();
M2C_UNK func_0041A3B0();
extern M2C_UNK State_none_006B44B8_vtable;

void State_none_006B44B8_delete(M2C_UNK **arg0) {
    *arg0 = &State_none_006B44B8_vtable;
    func_00378190(arg0);
    func_0041A3B0(arg0);
}
