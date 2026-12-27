#include "common.h"
#include "m2c_macros.h"

M2C_UNK enemy_ActionMachine_dispatch(void *, M2C_UNK);

/* Requests completion of the current move when the player comes within reach. */
void PowerLoaderPlayerInReach_onSeen(void *arg0) {
    enemy_ActionMachine_dispatch(M2C_FIELD(arg0, s32 *, 4) + 0x474, 2);
}
