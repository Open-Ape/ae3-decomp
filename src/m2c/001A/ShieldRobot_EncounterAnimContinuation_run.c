#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_shi_Machine_dispatch(void *, M2C_UNK);

/* Requests the encounter sequence and stops the puppet's turn toward the player when the encounter animation ends. */
void ShieldRobot_EncounterAnimContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    zak_shi_Machine_dispatch(arg2, 4);
    M2C_FIELD(M2C_FIELD(arg2, void **, 0x20), s8 *, 0xCC) = 0;
}
