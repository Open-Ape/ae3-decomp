#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_kiz_Machine_dispatch(void *, M2C_UNK);

/* Requests Follow and stops the puppet's automatic turn when the encounter animation ends. */
void enemy_Camera_EncounterAnimContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    zak_kiz_Machine_dispatch(arg2, 4);
    M2C_FIELD(M2C_FIELD(arg2, void **, 0x2C), s8 *, 0xCC) = 0;
}
