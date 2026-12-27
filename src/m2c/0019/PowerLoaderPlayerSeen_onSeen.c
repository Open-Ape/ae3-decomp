#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_pow_Machine_dispatch(void *, M2C_UNK);
M2C_UNK enemy_ActionMachine_dispatch(void *, M2C_UNK);

/* Cancels the current move and requests Encounter when the player comes into view. */
void PowerLoaderPlayerSeen_onSeen(void *arg0) {
    enemy_ActionMachine_dispatch(M2C_FIELD(arg0, void **, 4) + 0x474, 1);
    zak_pow_Machine_dispatch(M2C_FIELD(arg0, void **, 4), 5);
}
