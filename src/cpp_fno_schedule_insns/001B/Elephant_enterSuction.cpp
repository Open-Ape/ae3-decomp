/* matching device: -fno-schedule-insns for the retail instruction order. */
#include "common.h"

/* Layouts inferred from field offsets and the step initialization calls. */
struct Handler {
    const void *vt;
};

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
    Handler *handler;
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

struct Table {
    u8 pad[0x38];
    void **entries;
    s32 count;
    void *get(s32 i) const { return i < count ? entries[i] : 0; }
};
struct State {
    u8 pad[0x1C];
    Handler *table;
    void *item;
    s32 timer;
    bool flag, pad29, active;
};
enum Mode { MODE_IDLE, MODE_TURN };
struct Self {
    u8 pad[0x20];
    Param *param;
    u8 pad24[4];
    Body *body;
    u8 pad2C[0x70 - 0x2C];
    Table *table;
    u8 pad74[0x3D0 - 0x74];
    Mover mover;
    u8 pad458[0x4F0 - 0x458];
    State state;
    u8 pad51C[8];
    Handler *handler;
    u8 pad528[8];
    u8 steps[0x5A4 - 0x530];
    u8 next[0x6CC - 0x5A4];
    Mode mode;
};

extern Handler D_00735630;
extern s8 D_00735A70;
extern Handler D_00735A78;
extern const void *Elephant_SuctionMoveContinuation_vtable;
extern "C" {
s32 enemy_ActionMachine_dispatch(void *, s32);
void enemy_Move_begin(Mover *, f32, f32, f32);
}

/* Starts suction with the walking sequence for the mammoth or clip 2 for the regular elephant. */
extern "C" s32 Elephant_enterSuction(Self *self)
{
    f32 zero = 0.0f;
    Mover *mover = &self->mover;
    /* matching device: make the zero before the body is read. */
    asm("" : "+r"(self) : "f"(zero));
    Body *b = self->body;
    State *state = &self->state;
    b->unk148 = -1;
    b->unk170 = 1;
    b->unk154 = zero;
    b->unk14C = zero;
    b->unk158 = zero;
    b->unk150 = -1;
    if (self->mode == MODE_TURN) {
        if (!D_00735A70) {
            /* matching device: write the guard before its handler. */
            *(volatile s8 *)&D_00735A70 = 1;
            D_00735A78.vt = &Elephant_SuctionMoveContinuation_vtable;
        }
        Body *body = self->body;
        Param *p = self->param;
        self->mover.body = body;
        f32 degrees = p->unk208;
        f32 angle = degrees * 0.01745329052f;
        self->mover.b69 = true;
        f32 y = p->unk1F8;
        self->mover.mode = 2;
        f32 x = p->unk200;
        enemy_Move_begin(mover, x, y, angle);
        self->mover.unk6C = self->mover.unk60 = self->mover.unk64 = 0.0f;
        self->mover.b68 = false;
        self->mover.b6B = false;
        self->mover.handler = &D_00735A78;
        enemy_ActionMachine_dispatch(self->mover.steps, 3);
        self->state.timer = 0;
        self->state.flag = false;
        self->state.table = &D_00735630;
        self->state.active = false;
    } else {
        state->item = self->table->get(2);
        state->timer = 0;
        state->flag = false;
        state->active = true;
    }
    self->handler = 0;
    enemy_ActionMachine_dispatch(self->steps, 3);
    enemy_ActionMachine_dispatch(self->next, 3);
    return 0;
}
