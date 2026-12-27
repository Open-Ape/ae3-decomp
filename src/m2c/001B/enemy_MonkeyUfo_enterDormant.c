#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_MonkeyUfo.h"

M2C_UNK enemy_ActionMachine_dispatch(void *, M2C_UNK);
extern M2C_UNK D_00734C00;

/* Sets the hit reaction guard and requests the dormant animation with no completion callback. */
s32 enemy_MonkeyUfo_enterDormant(enemy_MonkeyUfo *self) {
    self->unknown_703 = 1;
    self->state_timer = 0;
    self->state_flag = 0;
    self->state = &D_00734C00;
    self->state_active = 0;
    *(s32 *)&self->handler5EC = 0;
    enemy_ActionMachine_dispatch(&self->steps, 3);
    return 0;
}
