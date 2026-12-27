#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Thief.h"

extern M2C_UNK enemy_Thief_TeleportAnimContinuation_vtable;
extern M2C_UNK D_00732DC0;
extern s8 D_00732F30;
extern M2C_UNK *D_00732F38;

/* Cancels movement and requests the teleport motion with its completion callback. */
s32 enemy_Thief_enterTeleport(enemy_Thief *self) {
    if (D_00732F30 == 0) {
        D_00732F30 = 1;
        D_00732F38 = &enemy_Thief_TeleportAnimContinuation_vtable;
    }
    *(s32 *)&self->mover_handler = 0;
    enemy_ActionMachine_dispatch(&self->mover_steps, 1);
    self->state_timer = 0;
    self->state_flag = 0;
    *(M2C_UNK **)&self->unknown_5B4 = &D_00732DC0;
    self->state_active = 0;
    self->second = &D_00732F38;
    enemy_ActionMachine_dispatch(&self->steps, 3);
    return 0;
}
