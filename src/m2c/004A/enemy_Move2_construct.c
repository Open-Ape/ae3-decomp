#include "common.h"
#include "game/enemies/enemy_Move2.h"
extern s32 enemy_Move2_vtable;

/* Initializes the secondary movement action and records its owning ground behavior during construction. */
void enemy_Move2_construct(enemy_Move2 *self, s32 arg1) {
    s32 var_t6;

    *(s32 *)&self->owner = arg1;
    self->vtable = &enemy_Move2_vtable;
    var_t6 = 1;
    do {
        --var_t6;
    } while (var_t6 != -1);
}
