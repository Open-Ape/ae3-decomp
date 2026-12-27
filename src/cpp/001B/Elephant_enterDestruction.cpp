#include "common.h"
#include "game/enemies/Elephant.h"

/* Layouts inferred from field offsets and the step initialization calls. */
struct Handler {
    const void *vt;
};

struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i < count ? entries[i] : 0; }
};
struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};

extern "C" int enemy_ActionMachine_dispatch(void *, int);

struct Body {
    u8 pad[0x148];
    s32 unk148;
    f32 unk14C;
    s32 unk150;
    f32 unk154;
    f32 unk158;
    u8 pad15C[0x170 - 0x15C];
    s32 unk170;
};

extern s8 D_00735AF0;
extern Handler D_00735B00;
extern const void *Elephant_DestructionAnimContinuation_vtable;
extern s8 D_00735AF8;
extern Handler D_00735B08;
extern const void *Elephant_DestructionTimerContinuation_vtable;

struct Name { s128 lo, hi; };
extern "C" {
void gunpod_Machine_dispatch(void *, int);
void *stage_getAreaName();
s32 *getGameValues();
void Octaword_fromText(Name *, const char *);
void Variables_setNumber(s32 *, Name *, s32);
int snprintf(char *, u32, const char *, ...);
extern char D_006D55A0[];

/* Starts the breakup animation, triggers gun destruction and schedules small explosions while recording the defeat
 * under the current area name. */
int Elephant_enterDestruction(Elephant *p)
{
    char buffer[32] __attribute__((aligned(16)));
    Name name;
    /* matching device: keep the first step address in a0 through guard initialization. */
    register void *first asm("a0") = &p->mover_steps;
    if (!D_00735AF0) {
        /* matching device: store the guard before installing its table. */
        *(volatile s8 *)&D_00735AF0 = 1;
        D_00735B00.vt = &Elephant_DestructionAnimContinuation_vtable;
    }
    if (!D_00735AF8) {
        /* matching device: store the guard before installing its table. */
        *(volatile s8 *)&D_00735AF8 = 1;
        D_00735B08.vt = &Elephant_DestructionTimerContinuation_vtable;
    }

    Body *b = *(Body **)&p->body;
    b->unk170 = 1;
    b->unk150 = -1;
    b->unk148 = -1;
    b->unk158 = b->unk14C = b->unk154 = 0.0f;
    enemy_ActionMachine_dispatch(first, 1);

    State *state = (State *)(&p->state);
    state->item = (*(Table **)&p->table)->get(13);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    *(Handler **)&p->handler = &D_00735B00;
    Name *dest = &name;
    enemy_ActionMachine_dispatch(&p->steps, 3);
    p->unknown_628 = 0.2f;
    p->unknown_62C = 50;
    p->unknown_624 = 0.2f;
    *(Handler **)&p->port630_value = &D_00735B08;
    enemy_ActionMachine_dispatch(&p->link63C, 3);
    gunpod_Machine_dispatch(&p->action, 2);
    snprintf(buffer, 32, D_006D55A0, stage_getAreaName());
    s32 *target = getGameValues();
    Octaword_fromText(dest, buffer);
    Variables_setNumber(target, dest, 1);
    return 0;
}
}
