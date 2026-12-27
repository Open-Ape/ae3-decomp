#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK State_included_vtable;

void State_included_delete(M2C_UNK **arg0) {
    *arg0 = &State_included_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
