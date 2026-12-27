#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Thief.h"

M2C_UNK zak_dro_Machine_dispatch(s32, M2C_UNK);
M2C_UNK Debris_update(void *);
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Updates any active debris and requests the ghost state when the debris reaches state 4. */
s32 enemy_Thief_updateDestruction(enemy_Thief *self, s32 arg1) {
    void *temp_s0;

    temp_s0 = self->unknown_1C;
    if (temp_s0 != NULL) {
        Debris_update(temp_s0);
        if (M2C_FIELD(temp_s0, s32 *, 0x4C) == 4) {
            zak_dro_Machine_dispatch(arg1, 9);
        }
    }
    return 0;
}
