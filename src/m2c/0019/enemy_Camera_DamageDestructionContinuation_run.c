#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_kiz_Machine_dispatch(void *, M2C_UNK);

/* Dispatches the Destruction event if invoked as a damage continuation. */
void enemy_Camera_DamageDestructionContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    zak_kiz_Machine_dispatch(arg2, 2);
}
