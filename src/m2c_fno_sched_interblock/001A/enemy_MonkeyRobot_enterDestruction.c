/* matching device: -fno-sched-interblock keeps the first receiver in the guard branch slot. */
#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_MonkeyRobot.h"

int enemy_ActionMachine_dispatch(void *, s32);
void enemy_MonkeyRobotMagazine_drop(void *);
void *stage_getAreaName(void);
s32 *getGameValues(void);
typedef struct { s128 lo, hi; } Name;
Name Octaword_fromText(const char *);
void Variables_setNumber(s32 *, Name *, s32);
int snprintf(char *, u32, const char *, ...);
extern M2C_UNK enemy_MonkeyRobot_DestructionTimerContinuation_vtable;
extern char D_006D3CF0[];
extern s8 D_007349C8;
extern M2C_UNK *D_007349D0;

/* The table, state and name fields are inferred from their use below. */
s32 enemy_MonkeyRobot_enterDestruction(enemy_MonkeyRobot *self)
{
    char buffer[0x20] __attribute__((aligned(16)));
    Name name;
    s32 *target;
    s32 item;
    void *table;
    void *state;

    void *head = self->motions18E0;
    if (D_007349C8 == 0) {
        D_007349C8 = 1;
        D_007349D0 = &enemy_MonkeyRobot_DestructionTimerContinuation_vtable;
    }
    self->tracking = 0;
    enemy_MonkeyRobotMagazine_drop(head);
    enemy_MonkeyRobotMagazine_drop(&self->motions18E0[176]);
    s32 limit = 2;
    table = self->unknown_B0;
    state = &self->child4;
    item = 0;
    if (M2C_FIELD(table, s32 *, 0x3C) > limit) {
        item = M2C_FIELD(M2C_FIELD(table, void **, 0x38), s32 *, 8);
    }
    M2C_FIELD(state, s32 *, 0x20) = item;
    M2C_FIELD(state, s8 *, 0x2A) = 1;
    M2C_FIELD(state, s8 *, 0x28) = 0;
    M2C_FIELD(state, s32 *, 0x24) = 0;
    *(s32 *)&self->handler = 0;
    enemy_ActionMachine_dispatch(&self->steps, 3);
    self->unknown_6C8 = 0.1f;
    self->unknown_6CC = 0x1E;
    self->unknown_6C4 = 0.1f;
    *(M2C_UNK ***)&self->port6D0_value = &D_007349D0;
    enemy_ActionMachine_dispatch(&self->part6DC, 3);

    snprintf(buffer, 0x20, D_006D3CF0, stage_getAreaName());
    target = getGameValues();
    name = Octaword_fromText(buffer);
    Variables_setNumber(target, &name, 1);
    return 0;
}
