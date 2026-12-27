#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_dro_Machine_dispatch(void *, M2C_UNK);
M2C_UNK Puppet_setOptions(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
extern M2C_UNK D_00732E40;

/* Clears a puppet flag, applies the end option and requests the encounter sequence when the entry move finishes. */
void enemy_Thief_EncounterMoveContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg2, void **, 0x3C);
    M2C_FIELD(temp_a0, s8 *, 0xCC) = 0;
    Puppet_setOptions(temp_a0, &D_00732E40, 0, 0);
    zak_dro_Machine_dispatch(arg2, 7);
}
