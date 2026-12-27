#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_btk_Machine_dispatch(void *, M2C_UNK);
M2C_UNK enemy_ActionMachine_dispatch(s32, M2C_UNK);

/* Cancels the current movement and requests an encounter when the player is spotted. */
void ButankoPlayerSeen_onSeen(void *arg0) {
    enemy_ActionMachine_dispatch(M2C_FIELD(arg0, void **, 4) + 0x4E4, 1);
    zak_btk_Machine_dispatch(M2C_FIELD(arg0, void **, 4), 5);
}
