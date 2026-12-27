#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct();
M2C_UNK operator_delete();
extern s32 AimTarget_vtable;

/* Releases the handle to the player entity and frees the target object. */
void CatchTarget_Player_delete(s32 **arg0) {
    s32 **var_s0;

    var_s0 = arg0;
    *var_s0 = &AimTarget_vtable;
    EntityHandle_destruct((u8 *)arg0 + 0x60);
    operator_delete(var_s0);
    return;
}
