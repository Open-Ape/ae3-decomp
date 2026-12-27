#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK State_kite_vtable;

void State_kite_delete(M2C_UNK **arg0) {
    *arg0 = &State_kite_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
