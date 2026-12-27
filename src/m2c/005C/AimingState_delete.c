#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK AimingState_vtable;

void AimingState_delete(M2C_UNK **arg0) {
    *arg0 = &AimingState_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
