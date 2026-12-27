#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***boss_getGenie())(M2C_UNK, M2C_UNK);
M2C_UNK enemy_ActionMachine_dispatch();
s32 (***playerCamera_findInterface())(M2C_UNK);

/* Requests cancellation if the player has left the held action, even if the throw animation is still playing. */
s32 ElephantThrow_updateBusy(void *arg0, s32 arg1) {
    s32 (***temp_a0)(M2C_UNK);

    temp_a0 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 (****)(M2C_UNK), 0x688);
    if ((**temp_a0)(temp_a0) != 0x1C) {
        enemy_ActionMachine_dispatch(arg1, 1);
    }
    return 0;
}
