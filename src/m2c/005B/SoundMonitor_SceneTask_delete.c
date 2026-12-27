#include "common.h"
#include "m2c_macros.h"

M2C_UNK CTask_destruct_base();
M2C_UNK StateStack_destruct();
M2C_UNK operator_delete();
extern M2C_UNK SoundMonitor_SceneTask_vtable;

/* Destroys the debug task for scenes and gives back its memory. */
void SoundMonitor_SceneTask_delete(M2C_UNK *arg0) {
    M2C_UNK *var_s0;

    var_s0 = arg0;
    *var_s0 = &SoundMonitor_SceneTask_vtable;
    StateStack_destruct((u8 *)arg0 + 0x18);
    CTask_destruct_base(var_s0);
    operator_delete(var_s0);
    return;
}
