#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct();
M2C_UNK operator_delete();
M2C_UNK enemy_Move2_destruct();
M2C_UNK enemy_Idle_destruct();
extern M2C_UNK enemy_Action_vtable;
extern M2C_UNK GroundBehavior_vtable;
extern M2C_UNK zak_gnd_Process_vtable;
extern M2C_UNK enemy_event_motion_Process_vtable;

/* Destroys the ground behavior's handles and embedded controllers, then frees the object on virtual deletion. */
void GroundBehavior_delete(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &GroundBehavior_vtable;
    EntityHandle_destruct(arg0 + 0x658);
    EntityHandle_destruct(var_s0 + 0x630);
    enemy_Move2_destruct(var_s0 + 0x5D0);
    M2C_FIELD(var_s0, M2C_UNK **, 0x3B0) = &enemy_event_motion_Process_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x340) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x2C0) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x290) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x260) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x210) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x1D0) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x1A0) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x180) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0xF0) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0xC0) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x50) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x20) = &enemy_Action_vtable;
    enemy_Idle_destruct(var_s0 + 0x14);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &zak_gnd_Process_vtable;
    operator_delete(var_s0);
    return;
}
