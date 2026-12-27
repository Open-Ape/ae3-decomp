#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Attack.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern M2C_UNK enemy_Attack_vtable;

/* Initializes the attack base with no listener during derived construction. */
void enemy_Attack_construct_base(enemy_Attack *self) {
    *(s32 *)&self->task = 0;
    self->vtable = &enemy_Attack_vtable;
}
