#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK EntityState_vtable;

void EntityState_delete(M2C_UNK **arg0) {
    *arg0 = &EntityState_vtable;
    operator_delete(arg0);
}
