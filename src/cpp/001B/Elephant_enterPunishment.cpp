#include "common.h"

/* Layouts inferred from field offsets and the step initialization calls. */
struct Handler {
    const void *vt;
};

extern "C" int enemy_ActionMachine_dispatch(void *, int);

struct Param {
    u8 pad[0x1F8];
    f32 unk1F8;
    u8 pad1FC[0x200 - 0x1FC];
    f32 unk200;
    u8 pad204[0x208 - 0x204];
    f32 unk208;
};

struct Mover {
    u8 pad[0x4];
    void *body;
    u8 pad8[0x5C - 0x8];
    s32 mode;
    f32 unk60;
    f32 unk64;
    bool b68;
    bool b69;
    u8 pad6A;
    bool b6B;
    f32 unk6C;
    u8 pad70[0x78 - 0x70];
    void *handler;
    u8 pad7C[0x84 - 0x7C];
    u8 steps[4];
};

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

struct State {
    void *table;
    u8 pad4[4];
    s32 timer;
    bool flag, pad, active;
    u8 padF[9];
    Handler *handler;
};

struct Data { u8 pad[0x2C]; f32 speed; };
struct Self {
    u8 pad[0x1C];
    Data *data;
    Param *param;
    u8 pad24[4];
    Body *body;
    u8 pad2C[0x3D0 - 0x2C];
    Mover mover;
    u8 pad458[0x50C - 0x458];
    State state;
    u8 pad528[0x530 - 0x528];
    u8 steps[0x6D0 - 0x530];
    f32 timer;
};

extern u8 D_00735530[];
extern "C" void enemy_Move_begin(Mover *, f32, f32, f32);

extern s8 D_00735AA0;
extern Handler D_00735AB0;
extern const void *Elephant_PunishmentMoveContinuation_vtable;
extern s8 D_00735AA8;
extern Handler D_00735AB8;
extern const void *Elephant_PunishmentAnimContinuation_vtable;

/* Prepares a backward move and clears the delay before the next enemy can spawn. */
extern "C" int Elephant_enterPunishment(Self *self)
{
    /* matching device: keep the first step address in a0 through guard initialization. */
    register void *first asm("a0") = self->steps;
    if (!D_00735AA0) {
        /* matching device: store the guard before installing its table. */
        *(volatile s8 *)&D_00735AA0 = 1;
        D_00735AB0.vt = &Elephant_PunishmentMoveContinuation_vtable;
    }
    if (!D_00735AA8) {
        /* matching device: store the guard before installing its table. */
        *(volatile s8 *)&D_00735AA8 = 1;
        D_00735AB8.vt = &Elephant_PunishmentAnimContinuation_vtable;
    }

    Body *b = self->body;
    b->unk150 = -1;
    b->unk148 = -1;
    b->unk170 = 1;
    b->unk154 = b->unk158 = b->unk14C = 0.0f;
    self->state.timer = 0;
    self->state.flag = 0;
    self->state.table = D_00735530;
    self->state.active = 0;
    self->state.handler = &D_00735AB8;
    enemy_ActionMachine_dispatch(first, 3);

    Param *p = self->param;
    f32 turn = p->unk208 * 0.01745329052f;
    self->mover.body = self->body;
    self->mover.b69 = 1;
    self->mover.mode = 2;
    enemy_Move_begin(&self->mover, p->unk200, p->unk1F8, turn);
    self->mover.unk6C = self->mover.unk60 = 0.0f;
    self->mover.unk64 = self->data->speed;
    self->mover.b68 = 0;
    self->mover.b6B = 1;
    self->mover.handler = &D_00735AB0;
    enemy_ActionMachine_dispatch(self->mover.steps, 3);
    self->timer = 0.0f;
    return 0;
}
