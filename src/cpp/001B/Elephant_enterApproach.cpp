#include "common.h"
#include "game/enemies/Elephant.h"

extern const void *Elephant_ApproachMoveContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&Elephant_ApproachMoveContinuation_vtable) {}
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
extern const void *Elephant_ApproachAnimContinuation_vtable;

struct Handler2 {
    const void *vt;
    Handler2() : vt(&Elephant_ApproachAnimContinuation_vtable) {}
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

struct Data {
    u8 pad0[0x2C];
    f32 speed;
};

extern "C" void enemy_Move_begin(Mover *, f32, f32, f32);

/* Starts the approach walk with separate callbacks for movement completion and the end of the walking animation. */
extern "C" int Elephant_enterApproach(Elephant *p)
{
    static Handler handler;
    static Handler2 handler2;
    Body *b = *(Body **)&p->body;
    b->unk150 = -1;
    b->unk148 = -1;
    b->unk170 = 1;
    b->unk158 = b->unk14C = b->unk154 = 0.0f;
    State *state = (State *)(&p->state);
    state->item = (*(Table **)&p->table)->get(3);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    *(Handler2 **)&p->handler = &handler2;
    enemy_ActionMachine_dispatch(&p->steps, 3);
    Param *q = *(Param **)&p->param;
    ((Mover *)(&p->mover))->b69 = true;
    ((Mover *)(&p->mover))->body = *(Body **)&p->body;
    ((Mover *)(&p->mover))->mode = 2;
    enemy_Move_begin((Mover *)(&p->mover), q->unk200, q->unk1F8, q->unk208 * 0.017453291f);
    ((Mover *)(&p->mover))->unk6C = ((Mover *)(&p->mover))->unk60 = 0.0f;
    ((Mover *)(&p->mover))->unk64 = (*(Data **)&p->params)->speed;
    ((Mover *)(&p->mover))->b68 = false;
    ((Mover *)(&p->mover))->b6B = false;
    ((Mover *)(&p->mover))->handler = &handler;
    enemy_ActionMachine_dispatch(&p->mover_steps, 3);
    return 0;
}
