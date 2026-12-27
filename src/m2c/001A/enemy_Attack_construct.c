#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Attack.h"

extern M2C_UNK enemy_Attack_vtable;

/* Initializes an attack action that nobody listens to yet. */
void enemy_Attack_construct(enemy_Attack *self) {
    *(s32 *)&self->task = 0;
    self->vtable = &enemy_Attack_vtable;
}
