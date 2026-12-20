#include "common.h"

extern const void *D_006ACE50;

/* Layouts inferred from field offsets and the step initialization calls. */
struct Handler {
    const void *vt;
};

extern s8 D_00735AD0;
extern Handler D_00735AD8;

struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};

extern "C" int func_0018B5E8(void *, int);

typedef int Words __attribute__((vector_size(16)));
struct Name { Words lo, hi; };
extern Name D_006D5D30;

struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i >= 0 && i < count ? entries[i] : 0; }
};
struct Body {
    u8 pad[0x40];
    u128 pos;
};
struct Actor;
struct VTable {
    void *unused[2];
    s32 (*kind)(Actor *);
};
struct Actor { VTable *vt; };

struct Self {
    u8 pad[0x28];
    Body *body;
    u8 pad2C[0x70 - 0x2C];
    Table *table;
    u8 pad74[0x448 - 0x74];
    void *moverHandler;
    u8 pad44C[0x454 - 0x44C];
    u8 moverSteps[0x4F0 - 0x454];
    State state;
    u8 pad51C[0x524 - 0x51C];
    Handler *handler;
    u8 pad528[8];
    u8 steps[0x654 - 0x530];
    Actor *actor;
};

extern "C" s32 func_001B35E4(const Name &, u128, f32) throw();

extern "C" int func_001B770C(Self *self)
{
    /* matching device: keep the first step address in a0 through guard initialization. */
    register void *first asm("a0") = self->moverSteps;
    void *second = self->steps;
    if (!D_00735AD0) {
        /* matching device: store the guard before installing its table. */
        *(volatile s8 *)&D_00735AD0 = 1;
        D_00735AD8.vt = &D_006ACE50;
    }
    self->moverHandler = 0;
    func_0018B5E8(first, 1);
    self->handler = 0;
    func_0018B5E8(second, 1);

    Actor *actor = self->actor;
    /* matching device: reload the receiver after reading the actor pointer. */
    asm("" : "+r"(actor) : : "memory");
    s32 idx = actor->vt->kind(self->actor) == 2 ? 10 : 12;

    State *state = &self->state;
    state->item = self->table->get(idx);
    state->timer = 0;
    state->flag = 0;
    state->active = 1;
    self->handler = &D_00735AD8;
    func_0018B5E8(second, 3);
    u128 pos = self->body->pos;
    Name name;
    Name *dst = &name;
    *dst = D_006D5D30;
    func_001B35E4(name, pos, 1.0f);
    return 0;
}
