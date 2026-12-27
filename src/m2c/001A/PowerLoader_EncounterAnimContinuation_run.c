#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_pow_Machine_dispatch(void *, M2C_UNK);

/* Clears the hit reaction guard, requests the encounter sequence and clears a puppet flag when the encounter animation
 * ends. */
void PowerLoader_EncounterAnimContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    M2C_FIELD(arg2, s8 *, 0x6FD) = 0;
    zak_pow_Machine_dispatch(arg2, 6);
    M2C_FIELD(M2C_FIELD(arg2, void **, 0x30), s8 *, 0xCC) = 0;
}
