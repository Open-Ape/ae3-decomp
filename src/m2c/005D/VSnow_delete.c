#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK EntityOwnedEffectList_destruct();
M2C_UNK operator_delete();
extern M2C_UNK *VSnow_vtable;

void VSnow_delete(M2C_UNK *arg0) {
    M2C_UNK *var_s0;

    var_s0 = arg0;
    *var_s0 = &VSnow_vtable;
    EntityOwnedEffectList_destruct((u8 *)arg0 + 0x44);
    EntityState_destruct_base(var_s0);
    operator_delete(var_s0);
    return;
}
