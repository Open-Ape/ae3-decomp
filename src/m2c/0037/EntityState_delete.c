#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();
extern M2C_UNK EntityState_vtable;

void EntityState_delete(M2C_UNK **arg0) {
    *arg0 = &EntityState_vtable;
    func_0041A3B0(arg0);
}
