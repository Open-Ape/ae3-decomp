#include "common.h"
#include "m2c_macros.h"

M2C_UNK enemy_ActionMachine_dispatch(void *, M2C_UNK);

/* Requests movement cancellation when the player comes within reach. */
void enemy_MonkeyUfoPlayerInReach_onSeen(void *arg0) {
    enemy_ActionMachine_dispatch(M2C_FIELD(arg0, s32 *, 4) + 0x474, 1);
}
