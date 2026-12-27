#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/GroundGenerator.h"

M2C_UNK enemy_ActionMachine_dispatch(void *, M2C_UNK);
extern M2C_UNK GroundGenerator_DestructionTimerContinuation_vtable;
extern s8 D_00733050;
extern M2C_UNK *D_00733058;

/* Requests a destruction timer with a count of five and a 0.2-second interval between effects. */
s32 GroundGenerator_enterDestruction(GroundGenerator *self) {
    if (D_00733050 == 0) {
        D_00733050 = 1;
        D_00733058 = &GroundGenerator_DestructionTimerContinuation_vtable;
    }
    self->unknown_4D8 = 0.2f;
    self->unknown_4D4 = 0.2f;
    *(M2C_UNK ***)&self->unknown_4E8 = &D_00733058;
    self->unknown_4DC = 5;
    enemy_ActionMachine_dispatch(&self->unknown_4EC, 3);
    return 0;
}
