#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Butanko.h"

M2C_UNK enemy_Butanko_finishDestruction();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Finishes destruction once the wind-up key that fell off is gone, or at once if it never fell off. */
s32 enemy_Butanko_updateGhost(enemy_Butanko *self) {
    if (self->unknown_864 != 0) {
        enemy_Butanko_finishDestruction(self);
    }
    return 0;
}
