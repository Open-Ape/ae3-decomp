/* matching device: -fno-schedule-insns for the retail instruction order. */
#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_MonkeyUfo.h"

int enemy_ActionMachine_dispatch(void *, int);
s32 *getGameValues(void);
void Variables_setNumber(s32 *, s32, s32);
extern M2C_UNK enemy_MonkeyUfo_DestructionTimerContinuation_vtable;
extern s8 D_00735138;
extern M2C_UNK *D_00735140;

/* Cancels current actions, requests animation, starts the destruction timer and sets the UFO's game variable. */
s32 enemy_MonkeyUfo_enterDestruction(enemy_MonkeyUfo *self)
{
    s32 var_t3;
    void *temp_s1;
    void *temp_s2;
    void *temp_t4;
    void *temp_t5;
    void *temp_t7;

    void *first = &self->link464;
    temp_s2 = &self->steps654;
    temp_s1 = &self->steps;
    if (D_00735138 == 0) {
        D_00735138 = 1;
        D_00735140 = &enemy_MonkeyUfo_DestructionTimerContinuation_vtable;
    }
    self->unknown_6EC = 0;
    self->port450_value = 0;
    enemy_ActionMachine_dispatch(first, 1);
    self->handler650 = NULL;
    enemy_ActionMachine_dispatch(temp_s2, 1);
    *(s32 *)&self->handler5EC = 0;
    enemy_ActionMachine_dispatch(temp_s1, 1);
    *(s32 *)&self->handler5A8 = 0;
    enemy_ActionMachine_dispatch(&self->turnSteps, 1);
    s32 limit = 2;
    temp_t4 = self->clips;
    temp_t5 = &self->child4;
    var_t3 = 0;
    if (M2C_FIELD(temp_t4, s32 *, 0x3C) > limit) {
        var_t3 = M2C_FIELD(M2C_FIELD(temp_t4, void **, 0x38), s32 *, 8);
    }
    M2C_FIELD(temp_t5, s32 *, 0x20) = var_t3;
    M2C_FIELD(temp_t5, s8 *, 0x2A) = 1;
    M2C_FIELD(temp_t5, s32 *, 0x24) = 0;
    M2C_FIELD(temp_t5, s8 *, 0x28) = 0;
    *(s32 *)&self->handler5EC = 0;
    enemy_ActionMachine_dispatch(temp_s1, 3);
    self->unknown_63C = 0.1f;
    self->unknown_644 = 0xA;
    self->unknown_640 = 0.1f;
    self->handler650 = &D_00735140;
    enemy_ActionMachine_dispatch(temp_s2, 3);
    temp_t7 = self->model;
    M2C_FIELD(temp_t7, s8 *, 0xA2) = 0;
    M2C_FIELD(temp_t7, s32 *, 0xA4) = 0;
    Variables_setNumber(getGameValues(), (s32)((u8 *)self + 0x1950), 1);
    return 0;
}
