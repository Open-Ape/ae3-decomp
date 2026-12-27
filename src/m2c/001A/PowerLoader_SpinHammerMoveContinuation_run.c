#include "common.h"
#include "m2c_macros.h"

M2C_UNK enemy_ActionMachine_dispatch(void *, M2C_UNK);
M2C_UNK Puppet_setOptions(s32, M2C_UNK *, M2C_UNK, M2C_UNK);
extern M2C_UNK D_00733930;

/* Lets the attack motion go on to its end part and requests completion of the hammer action when its movement ends. */
void PowerLoader_SpinHammerMoveContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    Puppet_setOptions(M2C_FIELD(arg2, s32 *, 0x30), &D_00733930, 0, 0);
    enemy_ActionMachine_dispatch(arg2 + 0x658, 2);
}
