#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Shield.h"

M2C_UNK enemy_ActionMachine_dispatch(void *, M2C_UNK);
extern M2C_UNK enemy_Shield_DestructionTimerContinuation_vtable;
extern s8 D_00734100;
extern M2C_UNK *D_00734108;

/* Starts a 0.1-second timer for the break effect when the shield enters destruction. */
s32 enemy_Shield_enterDestruction(enemy_Shield *self) {
    if (D_00734100 == 0) {
        D_00734100 = 1;
        D_00734108 = &enemy_Shield_DestructionTimerContinuation_vtable;
    }
    self->unknown_398 = 0.1f;
    self->unknown_39C = 1;
    self->unknown_394 = 0.1f;
    *(M2C_UNK ***)&self->stateC_value = &D_00734108;
    enemy_ActionMachine_dispatch(&self->linkC, 3);
    return 0;
}
