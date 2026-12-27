#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Butanko.h"

M2C_UNK Zenmai_showBody(void *, M2C_UNK);
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Disables the shadow and filters the model to show only the falling wind-up key in the ghost state. */
s32 enemy_Butanko_enterGhost(enemy_Butanko *self) {
    M2C_FIELD(self->body, s8 *, 0xAC) = 0;
    Zenmai_showBody((u8 *)self + 0x7D0, 0);
    return 0;
}
