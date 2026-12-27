#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK BarrelClass_vtable;

void BarrelClass_delete(M2C_UNK **arg0) {
    *arg0 = &BarrelClass_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
