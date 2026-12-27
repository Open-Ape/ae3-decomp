#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK EntityOwnedEffectList_destruct();
M2C_UNK operator_delete();
extern void *VBrokenState_vtable;

void VBrokenState_delete(void ***arg0) {
    void ***var_s0;

    var_s0 = arg0;
    *var_s0 = &VBrokenState_vtable;
    EntityOwnedEffectList_destruct((u8 *)arg0 + 0x48);
    EntityState_destruct_base(var_s0);
    operator_delete(var_s0);
    return;
}
