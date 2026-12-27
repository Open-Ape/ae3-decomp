#include "common.h"
#include "m2c_macros.h"

s32 zak_gnd_Machine_dispatch(s32, s32);
M2C_UNK EntityHandle_assign(s32, s32);
s32 getPlayer();

/* When the player comes into view, requests an encounter and sets the player as the target if accepted. */
void GroundPlayerSeen_onSeen(void *arg0) {
    s32 temp_s0;

    if (zak_gnd_Machine_dispatch(M2C_FIELD(arg0, s32 *, 8), 7) == 0) {
        return;
    }
    temp_s0 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 8);
    EntityHandle_assign(temp_s0 + 0x168, getPlayer());
}
