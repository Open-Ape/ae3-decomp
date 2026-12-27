/* matching device: -Os -G0 -fno-strict-aliasing preserves instruction ordering and register allocation. */
#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/Gunpod.h"
int enemy_ActionMachine_dispatch(void *, int);
extern M2C_UNK Gunpod_DestructionTimerContinuation_vtable;
extern s8 D_00735B18;
extern M2C_UNK *D_00735B20;

/* Begins the destruction of the gun: starts the timer that lets it explode five times, 0.2 seconds apart. */
s32 Gunpod_enterDestruction(Gunpod *self) {
    void *temp_t7;

    if (D_00735B18 == 0) {
        D_00735B18 = 1;
        D_00735B20 = &Gunpod_DestructionTimerContinuation_vtable;
    }
    temp_t7 = self->model;
    M2C_FIELD(temp_t7, s8 *, 0xA2) = 0;
    M2C_FIELD(temp_t7, s32 *, 0xA4) = 0;
    self->unknown_3B0 = 0.2f;
    self->part3A4_data = 0.2f;
    *(M2C_UNK ***)&self->state3B8_value = &D_00735B20;
    self->unknown_3B4 = 5;
    enemy_ActionMachine_dispatch(&self->link3C4, 3);
    return 0;
}
