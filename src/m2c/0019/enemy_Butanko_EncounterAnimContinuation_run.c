#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_btk_Machine_dispatch(void *, M2C_UNK);

/* When the encounter animation ends, requests the encounter sequence and stops turning the puppet toward the player. */
void enemy_Butanko_EncounterAnimContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    zak_btk_Machine_dispatch(arg2, 6);
    M2C_FIELD(M2C_FIELD(arg2, void **, 0x30), s8 *, 0xCC) = 0;
}
