#include "common.h"
#include "m2c_macros.h"

M2C_UNK EnemyGenerator_boot(s32);
M2C_UNK zak_gen_Machine_dispatch(s32, M2C_UNK);

/* Requests Generation on sighting the player and starts automatic generation if a profile is loaded and the timer is
 * negative. */
void SkyGeneratorPlayerSeen_onSeen(void *arg0) {
    zak_gen_Machine_dispatch(M2C_FIELD(arg0, s32 *, 4), 3);
    EnemyGenerator_boot(M2C_FIELD(arg0, s32 *, 4) + 0x7C8);
}
