#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_btk_Machine_dispatch(void *, M2C_UNK);
M2C_UNK enemy_ActionMachine_dispatch(s32, M2C_UNK);

/* Cancels movement and requests the next sequence step when the player comes within reach. */
void ButankoPlayerInReach_onSeen(void *arg0) {
    enemy_ActionMachine_dispatch(M2C_FIELD(arg0, void **, 4) + 0x4E4, 1);
    zak_btk_Machine_dispatch(M2C_FIELD(arg0, void **, 4), 0xB);
}
