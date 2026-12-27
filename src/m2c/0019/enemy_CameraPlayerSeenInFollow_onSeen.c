#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_kiz_Machine_dispatch(void *, M2C_UNK);
M2C_UNK enemy_ActionMachine_dispatch(void *, M2C_UNK);
M2C_UNK EntityHandle_assign(void *, s32);

/* If the current target differs from the visible player, selects the player, cancels movement and requests Encounter. */
void enemy_CameraPlayerSeenInFollow_onSeen(void *arg0) {
    s32 temp_t6;
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 4);
    temp_t6 = M2C_FIELD(temp_t7, s32 *, 0x768);
    if (M2C_FIELD(temp_t7, s32 *, 0x770) != temp_t6) {
        EntityHandle_assign(temp_t7 + 0x770, temp_t6);
        enemy_ActionMachine_dispatch(M2C_FIELD(arg0, void **, 4) + 0x494, 1);
        zak_kiz_Machine_dispatch(M2C_FIELD(arg0, void **, 4), 3);
    }
}
